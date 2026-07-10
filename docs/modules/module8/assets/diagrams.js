window.MTT_MODULE_DIAGRAMS = `
<div class="matter-stack-ref">
  <strong>Overall Matter architecture:</strong>
  <a href="../matter-architecture.html">Matter-over-Thread System Architecture</a>
</div>

<section class="diagram-section" id="sys-arch">
  <h2>System Architecture — Capstone Smart Home</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TB
  CTRL[Matter Controller\nCHIP Tool / Cloud]
  OTBR[OTBR Raspberry Pi]
  subgraph Devices["Thread Mesh — MatterIoT-Mesh"]
    L[Smart Light\nM2 On/Off + Level]
    P[Smart Plug\nM3 On/Off]
    S[Env Sensor\nM8 Temperature]
  end
  VHW[Cloud Virtual HW\nvirtual-esp32-001]
  CTRL -->|CASE UDP :5540| OTBR
  OTBR --> L
  OTBR --> P
  OTBR --> S
  L --> VHW
  P --> VHW
  S --> VHW
  </pre></div>
</section>

<section class="diagram-section" id="seq-flow">
  <h2>Sequential Flow — End-to-End Capstone Validation</h2>
  <div class="diagram-wrap"><pre class="mermaid">
sequenceDiagram
  participant Lab as module8_lab_main
  participant Home as capstone_smart_home
  participant Ctrl as capstone_controller
  participant E2E as capstone_e2e_validate
  Lab->>Home: init + start_thread
  Lab->>Ctrl: commission_all (3 devices)
  Lab->>E2E: light ON, plug ON, read sensor
  E2E-->>Lab: MAT-REQ-036 pass
  Lab->>Lab: interop + production checklist
  </pre></div>
</section>

<section class="diagram-section" id="state-diag">
  <h2>State Diagram — Smart Home Operational Lifecycle</h2>
  <div class="diagram-wrap"><pre class="mermaid">
stateDiagram-v2
  [*] --> Designed
  Designed --> MeshReady: thread + OTBR
  MeshReady --> Commissioned: 3 devices on fabric
  Commissioned --> Operational: E2E validated
  Operational --> OTA: firmware update
  OTA --> Operational: apply complete
  Operational --> ProductionReady: checklist pass
  ProductionReady --> [*]
  </pre></div>
</section>

<section class="diagram-section" id="behaviour">
  <h2>Behaviour Diagram — Multi-Device Controller Actions</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TD
  CTRL[capstone_controller] --> L[set_light ON + dim]
  CTRL --> P[set_plug ON]
  CTRL --> S[read_sensor temp]
  L --> IM1[matter_interaction → Light]
  P --> IM2[matter_interaction → Plug]
  S --> VHW[vhw_sensor_read → cluster]
  IM1 --> TH[Thread unicast]
  IM2 --> TH
  VHW --> TH
  </pre></div>
</section>

<section class="diagram-section" id="api-ref">
  <h2>Function API Reference — Module 8</h2>
  <table class="data-table api-table">
    <thead><tr><th>Function</th><th>Header</th><th>Description</th></tr></thead>
    <tbody>
      <tr><td><code>capstone_smart_home_init()</code></td><td>capstone_smart_home.h</td><td>Design Light + Plug + Sensor</td></tr>
      <tr><td><code>capstone_smart_home_start_thread()</code></td><td>capstone_smart_home.h</td><td>Mesh, join, OTBR</td></tr>
      <tr><td><code>capstone_controller_commission_all()</code></td><td>capstone_controller.h</td><td>Commission 3 endpoints</td></tr>
      <tr><td><code>capstone_e2e_validate()</code></td><td>capstone_e2e_validation.h</td><td>MAT-REQ-036 validation</td></tr>
      <tr><td><code>capstone_interop_validate()</code></td><td>capstone_e2e_validation.h</td><td>MAT-REQ-038 interop demo</td></tr>
      <tr><td><code>capstone_env_sensor_design()</code></td><td>capstone_env_sensor.h</td><td>Temperature sensor device model</td></tr>
      <tr><td><code>capstone_production_checklist_run()</code></td><td>capstone_e2e_validation.h</td><td>MAT-REQ-037 readiness gate</td></tr>
    </tbody>
  </table>
</section>
`;
