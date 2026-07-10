window.MTT_MODULE_DIAGRAMS = `
<div class="matter-stack-ref">
  <strong>Overall Matter architecture:</strong>
  <a href="../matter-architecture.html">Matter-over-Thread System Architecture (all modules)</a>
</div>

<section class="diagram-section" id="sys-arch">
  <h2>System Architecture — Smart Home Ecosystem</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TB
  subgraph Ecosystem["Multi-Vendor Smart Home"]
    APP1[Vendor A App]
    APP2[Vendor B App]
    MATTER[Matter Controller]
  end
  subgraph CSA["Matter IP Layer"]
    CL[Standard Clusters]
    FAB[Fabric / ACL]
  end
  subgraph Radios["Transport Options"]
    W[Wi-Fi]
    T[Thread]
    B[BLE commission]
  end
  APP1 --> MATTER
  APP2 --> MATTER
  MATTER --> CL
  CL --> FAB
  FAB --> W
  FAB --> T
  MATTER --> B
  </pre></div>
</section>

<section class="diagram-section" id="seq-flow">
  <h2>Sequential Flow — Ecosystem Analysis Lab</h2>
  <div class="diagram-wrap"><pre class="mermaid">
sequenceDiagram
  participant Trainee
  participant Lab as mtt_module1_lab
  participant Eco as iot_ecosystem_analyze
  participant Proto as protocol_compare
  Trainee->>Lab: Run lab executable
  Lab->>Eco: Enumerate vendor devices
  Eco-->>Lab: Device list + roles
  Lab->>Proto: Compare Zigbee/BLE/Wi-Fi/Matter
  Proto-->>Lab: Role matrix
  Lab-->>Trainee: Wireshark filter guide
  </pre></div>
</section>

<section class="diagram-section" id="state-diag">
  <h2>State Diagram — Device Interoperability Maturity</h2>
  <div class="diagram-wrap"><pre class="mermaid">
stateDiagram-v2
  [*] --> Proprietary
  Proprietary --> HubLocked: single vendor hub
  HubLocked --> CloudBridge: voice assistant bridge
  CloudBridge --> MatterCertified: CSA certification
  MatterCertified --> MultiFabric: multiple controllers
  MultiFabric --> [*]
  Proprietary --> Failed: no IP layer
  </pre></div>
</section>

<section class="diagram-section" id="behaviour">
  <h2>Behaviour Diagram — Protocol Role Selection</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TD
  Start([New IoT Device]) --> Q1{Mains powered?}
  Q1 -->|Yes| Q2{Need mesh?}
  Q1 -->|No battery| TH[Thread / Zigbee mesh]
  Q2 -->|Yes low power| TH
  Q2 -->|No high BW| WIFI[Wi-Fi Matter]
  TH --> MAT[Matter clusters on IPv6]
  WIFI --> MAT
  Start --> BLE[BLE for commissioning only]
  BLE --> MAT
  </pre></div>
</section>

<section class="diagram-section" id="api-ref">
  <h2>Function API Reference — Module 1</h2>
  <table class="data-table api-table">
    <caption>include/module1/*.h — Training APIs</caption>
    <thead><tr><th>Function</th><th>Header</th><th>Description</th></tr></thead>
    <tbody>
      <tr><td><code>iot_ecosystem_analyze()</code></td><td>iot_ecosystem.h</td><td>Compute interoperability score for ecosystem</td></tr>
      <tr><td><code>iot_ecosystem_print_inventory()</code></td><td>iot_ecosystem.h</td><td>Print multi-vendor device inventory</td></tr>
      <tr><td><code>iot_protocol_print_comparison_table()</code></td><td>protocol_compare.h</td><td>Compare Zigbee, BLE, Wi-Fi, Matter roles</td></tr>
      <tr><td><code>matter_sdk_print_stack()</code></td><td>matter_sdk_layers.h</td><td>Map CSA SDK stack to training code</td></tr>
      <tr><td><code>wireshark_demo_print_filter_guide()</code></td><td>wireshark_demo.h</td><td>Display capture filters for lab</td></tr>
    </tbody>
  </table>
</section>
`;
