# Eidos installer for Windows (PowerShell).
#   irm https://raw.githubusercontent.com/montanalabs/eidos/main/scripts/install.ps1 | iex
#
# Installs the `eidos` and `eidoc` commands into an isolated Python runtime under
# %USERPROFILE%\.eidos and links launchers into a directory on your PATH. Requires a
# Python 3.11+ interpreter already installed; never touches your global site-packages.
$ErrorActionPreference = 'Stop'

$Repo       = if ($env:EIDOS_REPO) { $env:EIDOS_REPO } else { 'montanalabs/eidos' }
$Ref        = if ($env:EIDOS_REF)  { $env:EIDOS_REF }  else { 'main' }
$EidosHome  = if ($env:EIDOS_HOME) { $env:EIDOS_HOME } else { Join-Path $env:USERPROFILE '.eidos' }
$InstallDir = if ($env:EIDOS_INSTALL_DIR) { $env:EIDOS_INSTALL_DIR } else { Join-Path $env:USERPROFILE '.local\bin' }

function Fail($msg) { Write-Host "error: $msg" -ForegroundColor Red; exit 1 }

# Find a Python 3.11+ interpreter.
$py = $null
foreach ($cand in @('python', 'python3', 'py')) {
  if (Get-Command $cand -ErrorAction SilentlyContinue) {
    $ok = & $cand -c 'import sys; raise SystemExit(0 if sys.version_info >= (3,11) else 1)' 2>$null
    if ($LASTEXITCODE -eq 0) { $py = $cand; break }
  }
}
if (-not $py) { Fail "Python 3.11+ is required but was not found. Install it from https://www.python.org/downloads/ and re-run." }

$pyver = & $py -c 'import platform;print(platform.python_version())'
Write-Host "`nInstalling Eidos (Python $pyver)`n" -ForegroundColor White

# Build the isolated runtime.
if (Test-Path "$EidosHome\venv") { Remove-Item -Recurse -Force "$EidosHome\venv" }
New-Item -ItemType Directory -Force -Path $EidosHome | Out-Null
& $py -m venv "$EidosHome\venv"
if ($LASTEXITCODE -ne 0) { Fail "could not create a virtual environment" }
$vpy = Join-Path $EidosHome 'venv\Scripts\python.exe'

& $vpy -m pip install --quiet --upgrade pip | Out-Null
Write-Host "  fetching the toolchain..." -ForegroundColor DarkGray
& $vpy -m pip install --quiet "eidos @ git+https://github.com/$Repo.git@$Ref"
if ($LASTEXITCODE -ne 0) { Fail "download/build failed for $Repo@$Ref (check your network, or pin a tag with `$env:EIDOS_REF='v0.1.0')" }

# Link the CLIs onto the PATH via .cmd launchers that target the isolated venv.
New-Item -ItemType Directory -Force -Path $InstallDir | Out-Null
foreach ($cmd in @('eidos', 'eidoc')) {
  $target = Join-Path $EidosHome "venv\Scripts\$cmd.exe"
  Set-Content -Path (Join-Path $InstallDir "$cmd.cmd") -Value "@echo off`r`n`"$target`" %*" -Encoding ASCII
}

$ver = (& (Join-Path $InstallDir 'eidos.cmd') --version 2>$null) -replace '^eidos\s+', 'v'
Write-Host "`n[OK] Installed Eidos $ver -> $InstallDir\{eidos,eidoc}" -ForegroundColor Green
Write-Host "     runtime: $EidosHome\venv" -ForegroundColor DarkGray

if (($env:PATH -split ';') -notcontains $InstallDir) {
  Write-Host "`nAdd to your PATH:  setx PATH `"$InstallDir;%PATH%`"" -ForegroundColor DarkGray
}

Write-Host "`nGet started:" -ForegroundColor White
Write-Host "  eidos new hello.do        scaffold a starter program"
Write-Host "  eidos check hello.do      prove it injection-safe (exit 0)"
Write-Host "  eidos run hello.do        run it"
Write-Host "  eidos --help              all commands"
Write-Host "`nDocs: https://github.com/montanalabs/eidos" -ForegroundColor DarkGray
