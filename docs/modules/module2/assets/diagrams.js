window.MTT_MODULE_DIAGRAMS = `
<div class="matter-stack-ref">
  <strong>Overall Matter architecture:</strong>
  <a href="../matter-architecture.html">Matter-over-Thread System Architecture</a>
</div>

<section class="diagram-section" id="sys-arch">
  <h2>System Architecture — Matter Data Model</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TB
  NODE[Matter Node\n64-bit Node ID]
  EP1[Endpoint 1\nDimmable Light 0x0101]
  EP2[Endpoint 2\noptional]
  C1[Cluster On/Off 0x0006]
  C2[Cluster Level 0x0008]
  C3[Cluster Identify 0x0003]
  NODE --> EP1
  NODE --> EP2
  EP1 --> C1
  EP1 --> C2
  EP1 --> C3
  C1 --> A1[Attribute OnOff bool]
  C2 --> A2[Attribute CurrentLevel 0-254]
  </pre></div>
</section>

<section class="diagram-section" id="seq-flow">
  <h2>Sequential Flow — Smart Light On/Off Command</h2>
  <div class="diagram-wrap"><pre class="mermaid">
sequenceDiagram
  participant App as smart_lighting_set_on_off
  participant IM as matter_interaction
  participant CL as On/Off cluster
  participant ACT as vhw_actuator
  App->>IM: invoke_command(ON/OFF)
  IM->>CL: matter_cluster_on_off_handle_command
  CL->>ACT: GPIO / actuator (best-effort)
  CL-->>IM: attribute updated
  IM-->>App: MTT_OK
  </pre></div>
</section>

<section class="diagram-section" id="state-diag">
  <h2>State Diagram — Dimmable Light</h2>
  <div class="diagram-wrap"><pre class="mermaid">
stateDiagram-v2
  [*] --> Off
  Off --> On: On command / level &gt; 0
  On --> Off: Off command / level = 0
  On --> Dimming: MoveToLevel
  Dimming --> On: target reached
  Off --> [*]
  </pre></div>
</section>

<section class="diagram-section" id="behaviour">
  <h2>Behaviour Diagram — Transport Selection</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart LR
  SEL[matter_transport_select] --> BLE[BLE\ncommission only]
  SEL --> TH[Thread\nModule 5-6]
  SEL --> WIFI[Wi-Fi]
  SEL --> ETH[Ethernet]
  TH --> SL[smart_lighting_system_design]
  </pre></div>
</section>

<section class="diagram-section" id="api-ref">
  <h2>Function API Reference — Module 2</h2>
  <table class="data-table api-table">
    <thead><tr><th>Function</th><th>Header</th><th>Description</th></tr></thead>
    <tbody>
      <tr><td><code>smart_lighting_system_design()</code></td><td>smart_lighting_system.h</td><td>Build node, endpoint, On/Off + Level clusters</td></tr>
      <tr><td><code>smart_lighting_set_on_off()</code></td><td>smart_lighting_system.h</td><td>Invoke On/Off cluster command</td></tr>
      <tr><td><code>smart_lighting_set_level()</code></td><td>smart_lighting_system.h</td><td>Set Level Control attribute 0–254</td></tr>
      <tr><td><code>smart_lighting_print_hierarchy()</code></td><td>smart_lighting_system.h</td><td>Print architecture tree</td></tr>
      <tr><td><code>matter_transport_select()</code></td><td>matter_transport_select.h</td><td>Choose Thread/Wi-Fi/Ethernet/BLE</td></tr>
      <tr><td><code>matter_architecture_print_data_model()</code></td><td>matter_architecture_walkthrough.h</td><td>Walkthrough Node/Endpoint/Cluster</td></tr>
    </tbody>
  </table>
</section>
`;
