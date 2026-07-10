window.MTT_MODULE_DIAGRAMS = `
<div class="matter-stack-ref">
  <strong>Overall Matter architecture:</strong>
  <a href="../matter-architecture.html">Matter-over-Thread System Architecture</a>
</div>

<section class="diagram-section" id="sys-arch">
  <h2>System Architecture — Security, OTA &amp; Diagnostics</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TB
  subgraph SEC["Security Layer"]
    PASE[PASE Commissioning]
    CASE[CASE Operational]
    ENC[AES-CCM Encrypt]
  end
  subgraph OTA["OTA Pipeline"]
    DL[Download from cloud URL]
    VER[SHA-256 Verify]
    APP[Apply / Reboot]
  end
  subgraph DBG["Diagnostics"]
    LOG[MTT_LOG levels]
    WS[Wireshark filters]
    OT[OpenThread sniffer]
  end
  PASE --> CASE --> ENC
  DL --> VER --> APP
  ENC --> LOG
  WS --> LOG
  </pre></div>
</section>

<section class="diagram-section" id="seq-flow">
  <h2>Sequential Flow — Secure Commission + OTA Deploy</h2>
  <div class="diagram-wrap"><pre class="mermaid">
sequenceDiagram
  participant Lab as module7_lab_main
  participant SC as secure_commissioning_lab
  participant COM as secure_communication_lab
  participant OTA as matter_ota_workflow
  Lab->>SC: PASE then CASE
  Lab->>COM: encrypt/decrypt verify
  Lab->>OTA: download verify apply
  OTA-->>Lab: MATTER_OTA_STATE_COMPLETE
  </pre></div>
</section>

<section class="diagram-section" id="state-diag">
  <h2>State Diagram — OTA State Machine</h2>
  <div class="diagram-wrap"><pre class="mermaid">
stateDiagram-v2
  [*] --> Idle
  Idle --> Downloading: matter_ota_start
  Downloading --> Verifying: download complete
  Verifying --> Applying: SHA-256 pass
  Verifying --> Error: integrity fail
  Applying --> Complete: matter_ota_apply
  Complete --> Idle: reboot
  Error --> Idle: abort
  </pre></div>
</section>

<section class="diagram-section" id="behaviour">
  <h2>Behaviour Diagram — Communication Failure Diagnosis</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TD
  FAIL[Failure detected] --> T{Failure type?}
  T -->|Commission| C[matter_diag_troubleshoot_commission]
  T -->|Session| S[Check PASE/CASE certs]
  T -->|Thread| TH[ot state / thread.mle]
  T -->|Interaction| IM[ACL + cluster ID]
  T -->|OTA| O[SHA-256 + cloud URL]
  C --> FIX[Apply fix + retest]
  S --> FIX
  TH --> FIX
  IM --> FIX
  O --> FIX
  </pre></div>
</section>

<section class="diagram-section" id="api-ref">
  <h2>Function API Reference — Module 7</h2>
  <table class="data-table api-table">
    <thead><tr><th>Function</th><th>Header</th><th>Description</th></tr></thead>
    <tbody>
      <tr><td><code>matter_secure_commissioning_lab_run()</code></td><td>matter_secure_commissioning_lab.h</td><td>PASE + CASE commissioning lab</td></tr>
      <tr><td><code>matter_secure_communication_lab_run()</code></td><td>matter_secure_communication_lab.h</td><td>Encrypt/decrypt round-trip</td></tr>
      <tr><td><code>matter_ota_workflow_run()</code></td><td>matter_ota_workflow.h</td><td>Full OTA download/verify/apply</td></tr>
      <tr><td><code>matter_comm_failure_diagnose()</code></td><td>matter_comm_failure_diagnosis.h</td><td>Guided troubleshooting checklist</td></tr>
      <tr><td><code>matter_debugging_lab_run()</code></td><td>matter_debugging_lab.h</td><td>Diagnostics dump + counters</td></tr>
      <tr><td><code>matter_security_encrypt()</code></td><td>security/matter_security.h</td><td>AES-CCM encrypt (core)</td></tr>
    </tbody>
  </table>
</section>
`;
