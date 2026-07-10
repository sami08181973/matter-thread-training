window.MTT_MODULE_DIAGRAMS = `
<div class="matter-stack-ref">
  <strong>Overall Matter architecture:</strong>
  <a href="../matter-architecture.html">Matter-over-Thread System Architecture</a>
</div>

<section class="diagram-section" id="sys-arch">
  <h2>System Architecture — Commissioning &amp; Interaction</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TB
  CTRL[Matter Controller]
  BLE[BLE Discovery]
  PASE[PASE Session]
  CASE[CASE Session]
  IM[Interaction Model]
  PLUG[Smart Plug Node]
  CTRL --> BLE --> PASE
  PASE --> CASE
  CASE --> IM
  IM -->|Read/Write/Invoke| PLUG
  </pre></div>
</section>

<section class="diagram-section" id="seq-flow">
  <h2>Sequential Flow — QR Commissioning + Smart Plug Control</h2>
  <div class="diagram-wrap"><pre class="mermaid">
sequenceDiagram
  participant PF as matter_pairing_flow
  participant COM as matter_commissioning
  participant SEC as matter_security
  participant PL as smart_plug_system
  PF->>COM: generate_payload(QR)
  PF->>COM: commission_start
  PF->>SEC: pase_establish
  PF->>SEC: case_establish
  PF->>COM: commission_complete
  PF->>PL: smart_plug_set_on_off(true)
  PL-->>PF: MTT_OK
  </pre></div>
</section>

<section class="diagram-section" id="state-diag">
  <h2>State Diagram — Commissioning Session</h2>
  <div class="diagram-wrap"><pre class="mermaid">
stateDiagram-v2
  [*] --> Idle
  Idle --> BLE_Discover: scan
  BLE_Discover --> PASE: setup PIN ok
  PASE --> Commissioning: active session
  Commissioning --> CASE: fabric join
  CASE --> Operational: complete
  Operational --> Idle: decommission
  PASE --> Failed: auth error
  Commissioning --> Failed: timeout
  </pre></div>
</section>

<section class="diagram-section" id="behaviour">
  <h2>Behaviour Diagram — Interaction Model Paths</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TD
  REQ[Client Request] --> T{Action type?}
  T -->|Read| R[matter_interaction_read_attribute]
  T -->|Write| W[matter_interaction_write_attribute]
  T -->|Invoke| I[matter_interaction_invoke_command]
  T -->|Subscribe| S[subscription stub]
  R --> CL[Cluster handler]
  W --> CL
  I --> CL
  CL --> RSP[Response / attribute store]
  </pre></div>
</section>

<section class="diagram-section" id="api-ref">
  <h2>Function API Reference — Module 3</h2>
  <table class="data-table api-table">
    <thead><tr><th>Function</th><th>Header</th><th>Description</th></tr></thead>
    <tbody>
      <tr><td><code>matter_pairing_flow_commission_qr()</code></td><td>matter_pairing_flow.h</td><td>Full QR commissioning + CASE</td></tr>
      <tr><td><code>matter_pairing_flow_commission_manual()</code></td><td>matter_pairing_flow.h</td><td>Manual pairing code path</td></tr>
      <tr><td><code>smart_plug_system_design()</code></td><td>smart_plug_system.h</td><td>On/Off Plug-in Unit data model</td></tr>
      <tr><td><code>smart_plug_set_on_off()</code></td><td>smart_plug_system.h</td><td>Controller invokes On/Off</td></tr>
      <tr><td><code>matter_interaction_lab_run()</code></td><td>matter_interaction_lab.h</td><td>Read/Write/Invoke lab on plug</td></tr>
      <tr><td><code>matter_commission_generate_payload()</code></td><td>matter/matter_commissioning.h</td><td>QR + manual code generation</td></tr>
    </tbody>
  </table>
</section>
`;
