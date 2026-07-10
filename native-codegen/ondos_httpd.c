/* ondos_httpd.c — a tiny CGI-style HTTP server for Ondos services. For each request it
 * maps the URL path -> $ONDOS_FETCH_route and the request body -> $ONDOS_FETCH_web, runs
 * the compiled service binary in a FRESH process, and returns its trace as the response.
 *
 * The untrusted body only ever travels through an environment variable — never the command
 * line — so the server itself preserves the injection-safety boundary: the service still
 * has to cross extract<Endpoint>/extract<T> before anything reaches a sink. cc only, no deps.
 *
 *   ondos-httpd <port> <service-binary>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

/* Run the service in a child with route/body in the environment; capture its stdout. */
static char *run_handler(const char *bin, const char *route, const char *body, int *ec) {
  int p[2];
  if (pipe(p) != 0) { *ec = -1; return strdup(""); }
  pid_t pid = fork();
  if (pid == 0) {
    dup2(p[1], STDOUT_FILENO);
    close(p[0]); close(p[1]);
    setenv("ONDOS_FETCH_route", route, 1);
    setenv("ONDOS_FETCH_web", body, 1);   /* untrusted — passed as data, never a command */
    execl(bin, bin, (char *)NULL);
    _exit(127);
  }
  close(p[1]);
  size_t cap = 65536, n = 0; char *buf = malloc(cap); ssize_t r;
  while ((r = read(p[0], buf + n, cap - 1 - n)) > 0) {
    n += (size_t)r;
    if (n >= cap - 1) { cap *= 2; buf = realloc(buf, cap); }
  }
  buf[n] = 0;
  close(p[0]);
  int st; waitpid(pid, &st, 0);
  *ec = WIFEXITED(st) ? WEXITSTATUS(st) : -1;
  return buf;
}

static void respond(int c, int code, const char *body) {
  const char *msg = code == 200 ? "OK" : code == 422 ? "Unprocessable Entity"
                  : code == 400 ? "Bad Request" : "Internal Server Error";
  char hdr[256];
  int n = snprintf(hdr, sizeof hdr,
    "HTTP/1.1 %d %s\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
    code, msg, strlen(body));
  (void)!write(c, hdr, (size_t)n); (void)!write(c, body, strlen(body));
}

static char *ci_find(char *h, const char *needle) {
  size_t ln = strlen(needle);
  for (char *p = h; *p; p++) if (strncasecmp(p, needle, ln) == 0) return p;
  return NULL;
}

static void handle(int c, const char *bin) {
  char req[65536]; size_t total = 0; ssize_t r; char *he = NULL;
  while (total < sizeof(req) - 1) {
    r = read(c, req + total, sizeof(req) - 1 - total);
    if (r <= 0) break;
    total += (size_t)r; req[total] = 0;
    if ((he = strstr(req, "\r\n\r\n"))) break;
  }
  if (!he) { respond(c, 400, "{\"error\":\"bad request\"}"); return; }

  char method[16] = {0}, path[2048] = {0};
  sscanf(req, "%15s %2047s", method, path);
  /* Liveness probe: answered by the server itself, without invoking the service (so a
   * load balancer / orchestrator healthcheck never trips the extract-refuse path). */
  if (strcmp(method, "GET") == 0 && strcmp(path, "/healthz") == 0) {
    respond(c, 200, "{\"status\":\"ok\"}"); return;
  }
  long clen = 0; char *cl = ci_find(req, "content-length:");
  if (cl) clen = atol(cl + 15);

  size_t bodystart = (size_t)(he + 4 - req);
  size_t have = total - bodystart;
  size_t bcap = (size_t)(clen > 0 ? clen : (long)have) + 2;
  char *body = malloc(bcap); memcpy(body, req + bodystart, have); size_t blen = have;
  while ((long)blen < clen && blen + 1 < bcap) {
    r = read(c, body + blen, bcap - 1 - blen);
    if (r <= 0) break; blen += (size_t)r;
  }
  body[blen] = 0;

  char *route = path; if (*route == '/') route++;
  char *q = strchr(route, '?'); if (q) *q = 0;

  int ec; char *out = run_handler(bin, route, body, &ec);
  if (ec == 0 && out[0]) respond(c, 200, out);
  else if (ec == 3) respond(c, 422, "{\"error\":\"rejected at the extract trust boundary\"}");
  else respond(c, 500, "{\"error\":\"handler error\"}");
  free(out); free(body);
}

int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: ondos-httpd <port> <service-binary>\n"); return 2; }
  int port = atoi(argv[1]); const char *bin = argv[2];
  signal(SIGPIPE, SIG_IGN);
  signal(SIGCHLD, SIG_IGN);   /* auto-reap request children — no zombies */
  int s = socket(AF_INET, SOCK_STREAM, 0);
  int opt = 1; setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof opt);
  /* Bind address: loopback by default (safe); override with $ONDOS_BIND (e.g. 0.0.0.0
   * to serve inside a container behind a proxy). */
  const char *bindaddr = getenv("ONDOS_BIND"); if (!bindaddr || !*bindaddr) bindaddr = "127.0.0.1";
  struct sockaddr_in a; memset(&a, 0, sizeof a);
  a.sin_family = AF_INET; a.sin_port = htons((unsigned short)port);
  if (strcmp(bindaddr, "0.0.0.0") == 0) a.sin_addr.s_addr = htonl(INADDR_ANY);
  else if (inet_pton(AF_INET, bindaddr, &a.sin_addr) != 1) {
    fprintf(stderr, "ondos serve: bad ONDOS_BIND '%s'\n", bindaddr); return 1; }
  if (bind(s, (struct sockaddr *)&a, sizeof a) != 0) { perror("ondos serve: bind"); return 1; }
  listen(s, 128);
  fprintf(stderr, "ondos serve: listening on http://%s:%d  (path -> route, body -> input)\n", bindaddr, port);
  /* One child process PER connection: concurrent requests, and each handler runs in its
   * own address space — belt-and-suspenders isolation on top of the per-request service fork. */
  for (;;) {
    int c = accept(s, 0, 0);
    if (c < 0) continue;
    pid_t pid = fork();
    if (pid == 0) {
      /* restore default SIGCHLD so run_handler's waitpid() can reap the SERVICE child
       * and read its exit code (inherited SIG_IGN auto-reaps it → ECHILD → wrong status). */
      signal(SIGCHLD, SIG_DFL);
      close(s); handle(c, bin); close(c); _exit(0);
    }
    close(c);
  }
}
