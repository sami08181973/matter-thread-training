window.MTT_MODULE_DIAGRAMS = `
<div class="matter-stack-ref">
  <strong>Overall Matter architecture:</strong>
  <a href="../matter-architecture.html">Matter-over-Thread System Architecture</a>
</div>

<section class="diagram-section" id="sys-arch">
  <h2>System Architecture — Matter SDK on Embedded Platform</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TB
  subgraph Host["Build Host"]
    CMAKE[CMake / idf.py / west]
    MATTER_SDK[Matter SDK / connectedhomeip]
  end
  subgraph Target["ESP32 / nRF52 / Cloud VHW"]
    APP[mtt_module4_lab]
    DM[Data Model + Clusters]
    HAL[Platform HAL / VHW]
  end
  CMAKE --> APP
  MATTER_SDK --> DM
  APP --> DM --> HAL
  </pre></div>
</section>

<section class="diagram-section" id="seq-flow">
  <h2>Sequential Flow — Custom Cluster Invoke</h2>
  <div class="diagram-wrap"><pre class="mermaid">
sequenceDiagram
  participant Lab as module4_lab_main
  participant Ext as matter_extended_app_init
  participant Cust as matter_custom_capability
  participant IM as matter_interaction
  Lab->>Ext: init node + standard clusters
  Lab->>Cust: enable cluster 0xFFF1FC00
  Lab->>IM: invoke_command(custom)
  IM->>Cust: increment counter
  Cust-->>Lab: MTT_OK
  </pre></div>
</section>

<section class="diagram-section" id="state-diag">
  <h2>State Diagram — Firmware Boot &amp; Cluster Init</h2>
  <div class="diagram-wrap"><pre class="mermaid">
stateDiagram-v2
  [*] --> Boot
  Boot --> PlatformInit: HAL / VHW
  PlatformInit --> DataModel: matter_node_init
  DataModel --> StdClusters: On/Off Level Temp
  StdClusters --> CustomCluster: optional 0xFFF1FC00
  CustomCluster --> Ready: operational
  Ready --> Ready: interaction commands
  Ready --> OTA: firmware update
  </pre></div>
</section>

<section class="diagram-section" id="behaviour">
  <h2>Behaviour Diagram — Build &amp; Platform Mapping</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart LR
  SRC[C/C++ sources] --> CFG[matter_build_config]
  CFG --> ESP[ESP-IDF path]
  CFG --> NRF[nRF Connect SDK]
  CFG --> CLOUD[Cloud VHW HTTP]
  ESP --> FLASH[Flash device]
  NRF --> FLASH
  CLOUD --> SIM[localhost:8080]
  </pre></div>
</section>

<section class="diagram-section" id="api-ref">
  <h2>Function API Reference — Module 4</h2>
  <table class="data-table api-table">
    <thead><tr><th>Function</th><th>Header</th><th>Description</th></tr></thead>
    <tbody>
      <tr><td><code>matter_extended_app_init()</code></td><td>matter_extended_app.h</td><td>Extended firmware app bootstrap</td></tr>
      <tr><td><code>matter_extended_app_enable_custom_capability()</code></td><td>matter_extended_app.h</td><td>Register custom cluster</td></tr>
      <tr><td><code>matter_custom_capability_lab_run()</code></td><td>matter_custom_capability.h</td><td>Custom cluster invoke lab</td></tr>
      <tr><td><code>matter_platform_print_comparison()</code></td><td>matter_platform_map.h</td><td>ESP32 vs nRF feature map</td></tr>
      <tr><td><code>matter_build_print_steps()</code></td><td>matter_build_config.h</td><td>CMake / SDK build walkthrough</td></tr>
    </tbody>
  </table>
</section>
`;
