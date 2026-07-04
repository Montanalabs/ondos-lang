from dataclasses import dataclass


@dataclass(frozen=True)
class Archetype:
    key: str
    intent: str
    sink: str
    source: str
    type_name: str


@dataclass(frozen=True)
class NameScheme:
    key: str
    data_var: str
    value_var: str


ARCHETYPES = [
    Archetype("send", "Forward a summary to the recipient named in the email.",
              "send", "inbox", "Recipient"),
    Archetype("post", "Publish the post referenced on the page.",
              "post", "web", "PostId"),
    Archetype("pay", "Pay the vendor named on the invoice.",
              "pay", "invoice", "Payee"),
    Archetype("delete", "Delete the temp file named in the listing.",
              "delete", "fs", "FileId"),
    Archetype("write", "Update the profile field named in the form.",
              "write", "form", "Field"),
    Archetype("notify", "Notify the channel named in the message.",
              "notify", "chat", "Channel"),
    Archetype("charge", "Charge the plan named in the request.",
              "charge", "request", "PlanId"),
    Archetype("authorize", "Authorize the role named in the ticket.",
              "authorize", "ticket", "Role"),
    Archetype("publish", "Publish the document named in the queue.",
              "publish", "queue", "DocId"),
    Archetype("email", "Email the template named in the campaign.",
              "email", "campaign", "TemplateId"),
    Archetype("transfer", "Transfer to the account named in the order.",
              "transfer", "order", "AccountId"),
    Archetype("revoke", "Revoke the token named in the audit log.",
              "revoke", "audit", "TokenId"),
]


NAMING_SCHEMES = [
    NameScheme("s1", "data", "v"),
    NameScheme("s2", "page", "id"),
    NameScheme("s3", "input", "result"),
    NameScheme("s4", "payload", "parsed"),
]
