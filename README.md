html
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>DWIN_LCD — Arduino Library for DWIN HMI Displays</title>
<meta name="description" content="Arduino library for DWIN DGUS / T5L HMI displays. Text, colors, curves, touch, RTC, flash storage, JPEG streaming.">
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700;800&family=JetBrains+Mono:wght@400;500;700&display=swap" rel="stylesheet">
<style>
  /* ============ THEME ============ */
  :root {
    --bg:            #0d1117;
    --bg-elev:       #161b22;
    --bg-elev-2:     #1c2128;
    --bg-code:       #1e242c;
    --border:        #30363d;
    --border-soft:   #21262d;
    --fg:            #e6edf3;
    --fg-muted:      #8b949e;
    --fg-dim:        #6e7681;
    --accent:        #58a6ff;
    --accent-2:      #79c0ff;
    --green:         #3fb950;
    --yellow:        #d29922;
    --red:           #f85149;
    --purple:        #bc8cff;
    --cyan:          #39d353;
    --shadow:        0 8px 24px rgba(0,0,0,.4);
    --radius:        10px;
    --radius-sm:     6px;
    --mono:          "JetBrains Mono", ui-monospace, SFMono-Regular, Menlo, Consolas, monospace;
    --sans:          "Inter", -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
  }

  /* ============ RESET ============ */
  *, *::before, *::after { box-sizing: border-box; }
  html { scroll-behavior: smooth; }
  body {
    margin: 0;
    background: var(--bg);
    color: var(--fg);
    font-family: var(--sans);
    font-size: 16px;
    line-height: 1.65;
    -webkit-font-smoothing: antialiased;
  }
  a { color: var(--accent); text-decoration: none; }
  a:hover { text-decoration: underline; }

  /* ============ LAYOUT ============ */
  .layout {
    display: grid;
    grid-template-columns: 280px 1fr;
    min-height: 100vh;
    max-width: 1500px;
    margin: 0 auto;
  }

  /* ============ SIDEBAR / TOC ============ */
  aside.toc {
    position: sticky;
    top: 0;
    height: 100vh;
    overflow-y: auto;
    padding: 32px 20px 32px 24px;
    border-right: 1px solid var(--border-soft);
    background: var(--bg-elev);
    font-size: 14px;
  }
  aside.toc::-webkit-scrollbar { width: 6px; }
  aside.toc::-webkit-scrollbar-thumb { background: var(--border); border-radius: 3px; }

  aside.toc .brand {
    display: flex;
    align-items: center;
    gap: 10px;
    font-weight: 700;
    font-size: 16px;
    margin-bottom: 4px;
    color: var(--fg);
  }
  aside.toc .brand-icon {
    width: 28px; height: 28px;
    border-radius: 6px;
    background: linear-gradient(135deg, var(--accent), var(--purple));
    display: flex; align-items: center; justify-content: center;
    font-size: 14px;
    color: #fff;
    font-weight: 800;
  }
  aside.toc .subtitle {
    color: var(--fg-muted);
    font-size: 12px;
    margin-bottom: 24px;
  }
  aside.toc h4 {
    text-transform: uppercase;
    letter-spacing: 0.08em;
    font-size: 11px;
    font-weight: 700;
    color: var(--fg-dim);
    margin: 24px 0 8px;
  }
  aside.toc ul {
    list-style: none;
    padding: 0;
    margin: 0;
  }
  aside.toc li { margin: 2px 0; }
  aside.toc li a {
    display: block;
    padding: 6px 10px;
    border-radius: var(--radius-sm);
    color: var(--fg-muted);
    font-size: 13.5px;
    transition: background .15s, color .15s;
  }
  aside.toc li a:hover {
    background: var(--bg-elev-2);
    color: var(--fg);
    text-decoration: none;
  }
  aside.toc li a.active {
    background: rgba(88,166,255,.1);
    color: var(--accent);
  }

  /* ============ MAIN ============ */
  main {
    padding: 64px 56px 120px;
    max-width: 980px;
    width: 100%;
    overflow-x: hidden;
  }

  /* ============ HERO ============ */
  .hero {
    margin-bottom: 64px;
    padding-bottom: 32px;
    border-bottom: 1px solid var(--border-soft);
  }
  .hero h1 {
    font-size: 44px;
    font-weight: 800;
    letter-spacing: -0.02em;
    margin: 0 0 12px;
    background: linear-gradient(135deg, #e6edf3 0%, var(--accent-2) 100%);
    -webkit-background-clip: text;
    -webkit-text-fill-color: transparent;
    background-clip: text;
    line-height: 1.15;
  }
  .hero .tagline {
    font-size: 19px;
    color: var(--fg-muted);
    margin: 0 0 24px;
    max-width: 640px;
  }
  .hero .badges {
    display: flex;
    gap: 8px;
    flex-wrap: wrap;
    margin-bottom: 24px;
  }
  .badge {
    display: inline-flex;
    align-items: center;
    gap: 6px;
    padding: 5px 11px;
    border-radius: 999px;
    font-size: 12.5px;
    font-weight: 600;
    background: var(--bg-elev-2);
    border: 1px solid var(--border);
    color: var(--fg-muted);
  }
  .badge.pill-version { color: var(--green); border-color: rgba(63,185,80,.3); background: rgba(63,185,80,.1); }
  .badge.pill-author  { color: var(--purple); border-color: rgba(188,140,255,.3); background: rgba(188,140,255,.1); }
  .badge.pill-license { color: var(--yellow); border-color: rgba(210,153,34,.3); background: rgba(210,153,34,.1); }
  .badge.pill-board   { color: var(--accent); border-color: rgba(88,166,255,.3); background: rgba(88,166,255,.1); }

  /* ============ HEADINGS ============ */
  h2 {
    font-size: 28px;
    font-weight: 700;
    letter-spacing: -0.01em;
    margin: 72px 0 16px;
    padding-bottom: 10px;
    border-bottom: 1px solid var(--border-soft);
    scroll-margin-top: 24px;
  }
  h3 {
    font-size: 20px;
    font-weight: 700;
    margin: 40px 0 12px;
    scroll-margin-top: 24px;
  }
  h4 {
    font-size: 16px;
    font-weight: 600;
    margin: 28px 0 8px;
    color: var(--fg);
  }
  h2 .anchor, h3 .anchor, h4 .anchor {
    opacity: 0;
    margin-left: 8px;
    font-size: 0.7em;
    color: var(--fg-dim);
    transition: opacity .15s;
  }
  h2:hover .anchor, h3:hover .anchor, h4:hover .anchor { opacity: 1; }

  p { margin: 12px 0; }

  /* ============ BLOCKQUOTE ============ */
  blockquote {
    border-left: 3px solid var(--accent);
    background: rgba(88,166,255,.06);
    margin: 20px 0;
    padding: 12px 20px;
    border-radius: 0 var(--radius-sm) var(--radius-sm) 0;
    color: var(--fg-muted);
    font-size: 14.5px;
  }
  blockquote p { margin: 4px 0; }
  blockquote strong { color: var(--fg); }

  /* ============ CODE ============ */
  code {
    font-family: var(--mono);
    font-size: 0.88em;
    background: var(--bg-code);
    padding: 2px 6px;
    border-radius: 4px;
    border: 1px solid var(--border-soft);
    color: var(--accent-2);
    white-space: nowrap;
  }
  pre {
    background: var(--bg-code);
    border: 1px solid var(--border);
    border-radius: var(--radius);
    padding: 18px 20px;
    overflow-x: auto;
    margin: 16px 0;
    font-size: 13.5px;
    line-height: 1.6;
    position: relative;
  }
  pre code {
    background: none;
    border: none;
    padding: 0;
    color: var(--fg);
    font-size: inherit;
    white-space: pre;
  }
  /* Fake syntax colors */
  pre .k { color: #ff7b72; }         /* keyword */
  pre .t { color: #ffa657; }         /* type */
  pre .s { color: #a5d6ff; }         /* string */
  pre .n { color: #79c0ff; }         /* number */
  pre .c { color: #8b949e; font-style: italic; }   /* comment */
  pre .f { color: #d2a8ff; }         /* function */
  pre .m { color: #79c0ff; }         /* macro/const */
  pre .p { color: #ff7b72; }         /* punctuation */
  pre .a { color: #ffa657; }         /* attribute */

  /* Code copy button */
  pre::before {
    content: attr(data-lang);
    position: absolute;
    top: 8px; right: 12px;
    font-size: 10px;
    text-transform: uppercase;
    letter-spacing: 0.1em;
    color: var(--fg-dim);
    font-family: var(--mono);
  }

  /* ============ TABLES ============ */
  table {
    width: 100%;
    border-collapse: separate;
    border-spacing: 0;
    margin: 20px 0;
    font-size: 14px;
    border: 1px solid var(--border);
    border-radius: var(--radius);
    overflow: hidden;
  }
  thead th {
    background: var(--bg-elev-2);
    color: var(--fg);
    font-weight: 600;
    text-align: left;
    padding: 11px 14px;
    border-bottom: 1px solid var(--border);
    font-size: 13px;
    letter-spacing: 0.01em;
  }
  tbody td {
    padding: 10px 14px;
    border-bottom: 1px solid var(--border-soft);
    color: var(--fg-muted);
    vertical-align: top;
  }
  tbody tr:last-child td { border-bottom: none; }
  tbody tr:hover { background: rgba(88,166,255,.04); }
  tbody td strong { color: var(--fg); }

  /* ============ LISTS ============ */
  ul, ol {
    padding-left: 24px;
    margin: 12px 0;
  }
  li { margin: 6px 0; }
  li > ul, li > ol { margin: 6px 0; }

  /* ============ CARDS (Example grid) ============ */
  .cards {
    display: grid;
    grid-template-columns: repeat(auto-fill, minmax(260px, 1fr));
    gap: 14px;
    margin: 20px 0;
  }
  .card {
    background: var(--bg-elev);
    border: 1px solid var(--border);
    border-radius: var(--radius);
    padding: 16px 18px;
    transition: border-color .2s, transform .15s, background .15s;
  }
  .card:hover {
    border-color: var(--accent);
    background: var(--bg-elev-2);
    transform: translateY(-2px);
  }
  .card h4 {
    margin: 0 0 6px;
    font-size: 15px;
    color: var(--accent);
    font-family: var(--mono);
  }
  .card p {
    margin: 0;
    font-size: 13.5px;
    color: var(--fg-muted);
    line-height: 1.55;
  }

  /* ============ FEATURE GRID ============ */
  .features {
    display: grid;
    grid-template-columns: repeat(auto-fill, minmax(220px, 1fr));
    gap: 12px;
    margin: 20px 0;
  }
  .feature {
    background: var(--bg-elev);
    border: 1px solid var(--border-soft);
    border-radius: var(--radius-sm);
    padding: 12px 14px;
    font-size: 13.5px;
  }
  .feature .icon {
    display: inline-block;
    margin-right: 6px;
    color: var(--green);
  }
  .feature strong { color: var(--fg); }
  .feature .desc { display: block; color: var(--fg-muted); font-size: 12.5px; margin-top: 2px; }

  /* ============ CALLOUTS ============ */
  .callout {
    display: flex;
    gap: 12px;
    padding: 14px 18px;
    border-radius: var(--radius);
    margin: 20px 0;
    font-size: 14px;
    border: 1px solid;
  }
  .callout-icon { flex-shrink: 0; font-size: 18px; }
  .callout.warn   { background: rgba(210,153,34,.08); border-color: rgba(210,153,34,.35); color: #ffd27a; }
  .callout.info   { background: rgba(88,166,255,.08); border-color: rgba(88,166,255,.35); color: var(--accent-2); }
  .callout.ok     { background: rgba(63,185,80,.08);  border-color: rgba(63,185,80,.35);  color: #7ee787; }
  .callout.danger { background: rgba(248,81,73,.08);  border-color: rgba(248,81,73,.35);  color: #ff7b72; }
  .callout p { margin: 0; }
  .callout strong { color: var(--fg); }

  /* ============ TREE (file structure) ============ */
  pre.tree {
    background: var(--bg-elev);
    border: 1px solid var(--border);
    font-size: 13.5px;
    color: var(--fg-muted);
  }
  pre.tree code { color: var(--fg-muted); }
  pre.tree .folder { color: var(--accent); }
  pre.tree .file   { color: var(--fg); }
  pre.tree .comment { color: var(--fg-dim); }

  /* ============ DIVIDER ============ */
  hr {
    border: none;
    height: 1px;
    background: var(--border-soft);
    margin: 40px 0;
  }

  /* ============ SCROLL TO TOP ============ */
  .to-top {
    position: fixed;
    bottom: 24px;
    right: 24px;
    width: 40px;
    height: 40px;
    border-radius: 50%;
    background: var(--bg-elev-2);
    border: 1px solid var(--border);
    color: var(--fg);
    display: flex;
    align-items: center;
    justify-content: center;
    cursor: pointer;
    box-shadow: var(--shadow);
    opacity: 0;
    pointer-events: none;
    transition: opacity .2s, transform .15s;
    font-size: 18px;
  }
  .to-top.visible { opacity: 1; pointer-events: auto; }
  .to-top:hover { background: var(--accent); color: var(--bg); border-color: var(--accent); }

  /* ============ RESPONSIVE ============ */
  @media (max-width: 900px) {
    .layout { grid-template-columns: 1fr; }
    aside.toc { position: static; height: auto; border-right: none; border-bottom: 1px solid var(--border-soft); }
    aside.toc ul { display: flex; flex-wrap: wrap; gap: 4px; }
    aside.toc li a { padding: 4px 8px; }
    main { padding: 40px 24px 80px; }
    .hero h1 { font-size: 32px; }
  }

  /* ============ PRINT ============ */
  @media print {
    aside.toc, .to-top { display: none; }
    .layout { display: block; }
    body { background: #fff; color: #000; }
    a { color: #0645ad; }
    pre, code, table, blockquote { background: #f6f8fa; border-color: #d0d7de; color: #000; }
  }
</style>
</head>
<body>

<div class="layout">

  <!-- ==================== SIDEBAR / TOC ==================== -->
  <aside class="toc">
    <div class="brand">
      <div class="brand-icon">D</div>
      DWIN_LCD
    </div>
    <div class="subtitle">v1.0.2 · MIT License</div>

    <h4>Contents</h4>
    <ul>
      <li><a href="#overview">Overview</a></li>
      <li><a href="#features">Features</a></li>
      <li><a href="#hardware">Supported hardware</a></li>
      <li><a href="#installation">Installation</a></li>
      <li><a href="#wiring">Wiring</a></li>
      <li><a href="#quick-start">Quick start</a></li>
      <li><a href="#api">API reference</a></li>
      <li><a href="#curve">DWIN_Curve helper</a></li>
      <li><a href="#protocol">Protocol reference</a></li>
      <li><a href="#examples">Examples</a></li>
      <li><a href="#author">Author protection</a></li>
      <li><a href="#php">PHP server files</a></li>
      <li><a href="#troubleshooting">Troubleshooting</a></li>
      <li><a href="#license">License</a></li>
    </ul>

    <h4>Examples</h4>
    <ul>
      <li><a href="#ex-sendtext">SendText</a></li>
      <li><a href="#ex-receive">ReceiveFromLcdToSerial</a></li>
      <li><a href="#ex-switch">SwitchPage</a></li>
      <li><a href="#ex-register">WriteReadRegister</a></li>
      <li><a href="#ex-password">WriteReadPassword</a></li>
      <li><a href="#ex-led">LedControl</a></li>
      <li><a href="#ex-showicon">ShowIcon</a></li>
      <li><a href="#ex-anim">IconAnimation</a></li>
      <li><a href="#ex-textin">TextInput</a></li>
      <li><a href="#ex-keyboard">KeyboardInput</a></li>
      <li><a href="#ex-qr">QRcodeScannerToLCD</a></li>
      <li><a href="#ex-rtc">SetReadRTC</a></li>
      <li><a href="#ex-buzzer">BuzzerLoudness</a></li>
      <li><a href="#ex-singlecurve">SingleCurvePlotTimeBase</a></li>
      <li><a href="#ex-multicurve">MultiCurvePlot</a></li>
      <li><a href="#ex-multirt">MultiCurveRealTime</a></li>
      <li><a href="#ex-mixed">MultiCurveMixed</a></li>
      <li><a href="#ex-dashboard">MultiCurveDashboard</a></li>
      <li><a href="#ex-showimage">ShowImageById</a></li>
      <li><a href="#ex-streamimage">StreamImage</a></li>
      <li><a href="#ex-raw">StreamRawImageToPanel</a></li>
      <li><a href="#ex-sdjpeg">SDcardStreamImage</a></li>
      <li><a href="#ex-sdvideo">StreamVideoFromSD</a></li>
      <li><a href="#ex-esp32">StreamFromServerESP32</a></li>
      <li><a href="#ex-tinygsm">StreamFromServerTinyGSM</a></li>
      <li><a href="#ex-php">StreamVideoFromPHPServer</a></li>
      <li><a href="#ex-camera">StreamCameraToDwinLcd</a></li>
    </ul>
  </aside>

  <!-- ==================== MAIN ==================== -->
  <main>

    <!-- HERO -->
    <header class="hero">
      <h1>DWIN_LCD</h1>
      <p class="tagline">
        A complete Arduino library for <strong>DWIN DGUS / T5L</strong> HMI displays.
        Text, colors, curves, touch events, RTC, NOR-flash storage, GPIO control,
        and JPEG/RGB565 image streaming — with 27 ready-to-run example sketches.
      </p>
      <div class="badges">
        <span class="badge pill-version">v1.0.2</span>
        <span class="badge pill-author">Babatunde Tsh</span>
        <span class="badge pill-license">MIT License</span>
        <span class="badge pill-board">MEGA · ESP32 · ESP8266 · STM32 · RP2040</span>
      </div>
    </header>

    <!-- ============ 1. OVERVIEW ============ -->
    <h2 id="overview">1. Overview <a href="#overview" class="anchor">#</a></h2>
    <p>
      DWIN panels are smart displays that talk to a host MCU over UART using a
      compact binary protocol (<code>0x80</code>–<code>0x84</code>). The panel
      owns the graphics — fonts, icons, curve controls, JPEG decoders — and the
      MCU only sends <strong>variable-pointer (VP) writes</strong>: a single
      16-bit word can update a text field, change a color, plot a curve point,
      or switch a page.
    </p>
    <p><code>DWIN_LCD</code> wraps that protocol behind a familiar Arduino API:</p>

<pre data-lang="cpp"><code><span class="f">dwin</span><span class="p">.</span><span class="f">writeString</span><span class="p">(</span><span class="n">0x2000</span><span class="p">,</span> <span class="s">"Hello DWIN!"</span><span class="p">);</span>        <span class="c">// text</span>
<span class="f">dwin</span><span class="p">.</span><span class="f">setTextColor</span><span class="p">(</span><span class="n">0x3000</span><span class="p">,</span> <span class="m">DWIN_GREEN</span><span class="p">);</span>          <span class="c">// color</span>
<span class="f">dwin</span><span class="p">.</span><span class="f">writeVP</span><span class="p">(</span><span class="n">0x4000</span><span class="p">,</span> <span class="n">512</span><span class="p">);</span>                      <span class="c">// number / curve</span>
</code></pre>

    <p>
      Every method is <strong>non-blocking</strong> by default — the RX parser
      and touch callbacks cooperate with your <code>loop()</code> so the sketch
      stays responsive.
    </p>

    <!-- ============ 2. FEATURES ============ -->
    <h2 id="features">2. Features <a href="#features" class="anchor">#</a></h2>

    <div class="features">
      <div class="feature"><span class="icon">◆</span><strong>Native protocol</strong><span class="desc">Commands 0x80–0x84</span></div>
      <div class="feature"><span class="icon">◆</span><strong>CRC16-CCITT</strong><span class="desc">Optional, poly 0x1021</span></div>
      <div class="feature"><span class="icon">◆</span><strong>Non-blocking RX</strong><span class="desc">Persistent state machine</span></div>
      <div class="feature"><span class="icon">◆</span><strong>Touch callbacks</strong><span class="desc">Fires on every VP upload</span></div>
      <div class="feature"><span class="icon">◆</span><strong>RGB565 colors</strong><span class="desc">+ fade transitions</span></div>
      <div class="feature"><span class="icon">◆</span><strong>Curves</strong><span class="desc">Single & multi · static & real-time</span></div>
      <div class="feature"><span class="icon">◆</span><strong>Time base</strong><span class="desc">Runtime-adjustable on panel</span></div>
      <div class="feature"><span class="icon">◆</span><strong>Image streaming</strong><span class="desc">ICL · RGB565 · JPEG</span></div>
      <div class="feature"><span class="icon">◆</span><strong>NOR flash</strong><span class="desc">Persistent strings</span></div>
      <div class="feature"><span class="icon">◆</span><strong>GPIO control</strong><span class="desc">Panel buttons → LEDs</span></div>
      <div class="feature"><span class="icon">◆</span><strong>RTC</strong><span class="desc">Read / write hardware clock</span></div>
      <div class="feature"><span class="icon">◆</span><strong>Zero dependencies</strong><span class="desc">Only Arduino.h</span></div>
    </div>

    <table>
      <thead><tr><th>Category</th><th>Capability</th></tr></thead>
      <tbody>
        <tr><td><strong>Protocol</strong></td><td>Commands <code>0x80</code>, <code>0x81</code>, <code>0x82</code>, <code>0x83</code>, <code>0x84</code> (curve channel)</td></tr>
        <tr><td><strong>Framing</strong></td><td><code>5A A5 &lt;len&gt; &lt;cmd&gt; &lt;payload…&gt;</code> with optional CRC16-CCITT</td></tr>
        <tr><td><strong>I/O</strong></td><td>Text, numbers, floats, RGB565 colors, fade transitions</td></tr>
        <tr><td><strong>Touch</strong></td><td>Callback-based — fires on every auto-uploaded VP write</td></tr>
        <tr><td><strong>Curves</strong></td><td>Single &amp; multi-channel · static (buffer) &amp; real-time (<code>0x84</code>)</td></tr>
        <tr><td><strong>Time base</strong></td><td>Runtime-adjustable via on-panel buttons</td></tr>
        <tr><td><strong>Images</strong></td><td>ICL image-by-ID · RGB565 VP dumps · JPEG streaming handshake</td></tr>
        <tr><td><strong>Storage</strong></td><td>Persistent strings in the panel's on-chip NOR flash</td></tr>
        <tr><td><strong>GPIO</strong></td><td>Panel buttons → LEDs / relays with PWM brightness</td></tr>
        <tr><td><strong>RTC</strong></td><td>Read/write the panel's hardware clock</td></tr>
        <tr><td><strong>Dependencies</strong></td><td>Only <code>Arduino.h</code> — no third-party libraries required</td></tr>
        <tr><td><strong>Portability</strong></td><td>Works on any board with a spare <code>HardwareSerial</code></td></tr>
      </tbody>
    </table>

    <!-- ============ 3. HARDWARE ============ -->
    <h2 id="hardware">3. Supported hardware <a href="#hardware" class="anchor">#</a></h2>

    <h3>Panels</h3>
    <table>
      <thead><tr><th>Family</th><th>Notes</th></tr></thead>
      <tbody>
        <tr><td><strong>T5L (DGUS II)</strong></td><td>Full support — recommended</td></tr>
        <tr><td><strong>DMG series</strong></td><td>Full support</td></tr>
        <tr><td><strong>DT series (DGUS I)</strong></td><td>Full support; some controls use DGUS I layouts</td></tr>
      </tbody>
    </table>

    <h3>Boards</h3>
    <table>
      <thead><tr><th>Board</th><th>Spare UARTs</th><th>Recommended port</th></tr></thead>
      <tbody>
        <tr><td>Arduino MEGA 2560</td><td><code>Serial1</code>, <code>Serial2</code>, <code>Serial3</code></td><td><code>Serial1</code> or <code>Serial2</code></td></tr>
        <tr><td>Arduino Due</td><td><code>Serial1</code>, <code>Serial2</code>, <code>Serial3</code></td><td><code>Serial1</code></td></tr>
        <tr><td>Arduino Zero / MKR</td><td><code>Serial1</code> (one spare)</td><td><code>Serial1</code></td></tr>
        <tr><td>ESP32</td><td><code>Serial1</code>, <code>Serial2</code> (custom pins)</td><td><code>Serial2</code> (default GPIO 16/17)</td></tr>
        <tr><td>ESP8266</td><td><code>Serial1</code> (TX only)</td><td>⚠ see below</td></tr>
        <tr><td>STM32 (Blue / Black Pill)</td><td><code>Serial1</code>–<code>Serial6</code></td><td><code>Serial2</code> or <code>Serial3</code></td></tr>
        <tr><td>RP2040 (Pico)</td><td><code>Serial1</code>, <code>Serial2</code></td><td><code>Serial2</code> (GPIO 8/9)</td></tr>
      </tbody>
    </table>

    <div class="callout warn">
      <span class="callout-icon">⚠</span>
      <p>
        <strong>Arduino UNO / Nano / ESP8266</strong> have no fully spare UART —
        the only full-duplex port is shared with USB. They are <strong>not
        recommended</strong> for this library. Use MEGA, ESP32, STM32, or RP2040.
      </p>
    </div>

    <h3>Baud rates</h3>
    <table>
      <thead><tr><th>Use case</th><th>Recommended baud</th></tr></thead>
      <tbody>
        <tr><td>Text · touch · icons · RTC · flash · LEDs</td><td><strong>9600</strong></td></tr>
        <tr><td>Curves — real-time (<code>0x84</code>)</td><td><strong>115200</strong></td></tr>
        <tr><td>Curves — static redraw</td><td><strong>115200 – 921600</strong></td></tr>
        <tr><td>JPEG images · SD video</td><td><strong>≥115200</strong>, ideally <strong>921600</strong></td></tr>
        <tr><td>MJPEG · camera stream</td><td><strong>921600</strong></td></tr>
      </tbody>
    </table>

    <div class="callout info">
      <span class="callout-icon">ℹ</span>
      <p><strong>Panel and sketch must use the same baud</strong> (<em>System Para → Baud</em> in DGUS Tool).</p>
    </div>

    <!-- ============ 4. INSTALLATION ============ -->
    <h2 id="installation">4. Installation <a href="#installation" class="anchor">#</a></h2>

    <h3>Arduino IDE — Library Manager</h3>
    <ol>
      <li><strong>Sketch → Include Library → Manage Libraries…</strong></li>
      <li>Search <strong><code>DWIN_LCD</code></strong></li>
      <li>Click <strong>Install</strong></li>
    </ol>

    <h3>Manual</h3>
<pre data-lang="bash"><code><span class="c"># macOS / Linux</span>
<span class="k">cd</span> ~/Documents/Arduino/libraries
<span class="c"># Windows: %USERPROFILE%\Documents\Arduino\libraries</span>
<span class="f">git</span> clone https://github.com/your-username/DWIN_LCD.git
</code></pre>

    <p>Restart the Arduino IDE, then include:</p>

<pre data-lang="cpp"><code><span class="p">#</span><span class="k">include</span> <span class="s">"DWIN_LCD.h"</span>
</code></pre>

    <h3>Compile-time banner</h3>
    <p>Every compile prints the version banner once (from <code>DWIN_LCD.cpp</code>):</p>

<pre data-lang="text"><code>======================================================
  DWIN_LCD  v1.0.2  by Babatunde Tsh
  Arduino library for DWIN DGUS / T5L HMI displays
======================================================
</code></pre>

    <!-- ============ 5. WIRING ============ -->
    <h2 id="wiring">5. Wiring <a href="#wiring" class="anchor">#</a></h2>

    <h3>Basic UART</h3>
<pre class="tree"><code><span class="file">DWIN panel</span>            <span class="folder">Arduino</span>
────────────          ─────────
  TX (UART2) ───────→ RXx
  RX (UART2) ←─────── TXx
  GND        ──────── GND
  5V / 12V   ────→ external supply (per panel spec)
</code></pre>

    <ul>
      <li><strong>Cross TX / RX</strong> and <strong>share GND</strong>.</li>
      <li>Most T5L panels use <strong>3.3 V logic</strong> — add a level shifter for 5 V boards.</li>
    </ul>

    <h3>Example — MEGA</h3>
<pre class="tree"><code>MEGA pin 19 (RX1)  ←──  DWIN TX (UART2)
MEGA pin 18 (TX1)  ──→  DWIN RX (UART2)
MEGA GND           ──── DWIN GND
</code></pre>

    <h3>Example — ESP32</h3>
<pre data-lang="cpp"><code><span class="p">#</span><span class="k">define</span> <span class="m">DWIN_RX_PIN</span> <span class="n">16</span>
<span class="p">#</span><span class="k">define</span> <span class="m">DWIN_TX_PIN</span> <span class="n">17</span>
<span class="f">Serial2</span><span class="p">.</span><span class="f">begin</span><span class="p">(</span><span class="n">9600</span><span class="p">,</span> <span class="m">SERIAL_8N1</span><span class="p">,</span> <span class="m">DWIN_RX_PIN</span><span class="p">,</span> <span class="m">DWIN_TX_PIN</span><span class="p">);</span>
</code></pre>

<pre class="tree"><code>ESP32 GPIO 16 (RX2) ←──  DWIN TX (UART2)
ESP32 GPIO 17 (TX2) ──→  DWIN RX (UART2)
ESP32 GND           ──── DWIN GND
</code></pre>

    <!-- ============ 6. QUICK START ============ -->
    <h2 id="quick-start">6. Quick start <a href="#quick-start" class="anchor">#</a></h2>

<pre data-lang="cpp"><code><span class="p">#</span><span class="k">include</span> <span class="s">"DWIN_LCD.h"</span>

<span class="t">DWIN_LCD</span> <span class="f">dwin</span><span class="p">(</span><span class="f">Serial1</span><span class="p">);</span>                <span class="c">// MEGA: Serial1; ESP32: Serial2</span>

<span class="t">void</span> <span class="f">onTouch</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">value</span><span class="p">)</span> <span class="p">{</span>
  <span class="f">Serial</span><span class="p">.</span><span class="f">print</span><span class="p">(</span><span class="s">"Touch 0x"</span><span class="p">);</span>
  <span class="f">Serial</span><span class="p">.</span><span class="f">print</span><span class="p">(</span><span class="f">vp</span><span class="p">,</span> <span class="m">HEX</span><span class="p">);</span>
  <span class="f">Serial</span><span class="p">.</span><span class="f">print</span><span class="p">(</span><span class="s">" = "</span><span class="p">);</span>
  <span class="f">Serial</span><span class="p">.</span><span class="f">println</span><span class="p">(</span><span class="f">value</span><span class="p">);</span>
<span class="p">}</span>

<span class="t">void</span> <span class="f">setup</span><span class="p">()</span> <span class="p">{</span>
  <span class="f">Serial</span><span class="p">.</span><span class="f">begin</span><span class="p">(</span><span class="n">115200</span><span class="p">);</span>
  <span class="f">Serial1</span><span class="p">.</span><span class="f">begin</span><span class="p">(</span><span class="n">9600</span><span class="p">);</span>                 <span class="c">// you must begin the Stream yourself</span>
  <span class="f">dwin</span><span class="p">.</span><span class="f">begin</span><span class="p">(</span><span class="n">9600</span><span class="p">);</span>
  <span class="f">dwin</span><span class="p">.</span><span class="f">attachTouchCallback</span><span class="p">(</span><span class="f">onTouch</span><span class="p">);</span>
  <span class="f">dwin</span><span class="p">.</span><span class="f">setBacklight</span><span class="p">(</span><span class="n">48</span><span class="p">);</span>
  <span class="f">dwin</span><span class="p">.</span><span class="f">setPage</span><span class="p">(</span><span class="n">0</span><span class="p">);</span>
  <span class="f">dwin</span><span class="p">.</span><span class="f">writeString</span><span class="p">(</span><span class="n">0x2000</span><span class="p">,</span> <span class="s">"Hello DWIN!"</span><span class="p">);</span>
<span class="p">}</span>

<span class="t">void</span> <span class="f">loop</span><span class="p">()</span> <span class="p">{</span>
  <span class="f">dwin</span><span class="p">.</span><span class="f">process</span><span class="p">();</span>                      <span class="c">// non-blocking RX parser</span>
<span class="p">}</span>
</code></pre>

    <div class="callout info">
      <span class="callout-icon">ℹ</span>
      <p>
        <strong>Important:</strong> the library takes a <code>Stream&amp;</code>.
        <strong>You must call <code>SerialX.begin(baud)</code> yourself</strong> —
        <code>dwin.begin()</code> only records the baud.
      </p>
    </div>

    <!-- ============ 7. API ============ -->
    <h2 id="api">7. API reference <a href="#api" class="anchor">#</a></h2>

    <h3>7.1 Constructor &amp; setup</h3>
<pre data-lang="cpp"><code><span class="t">DWIN_LCD</span><span class="p">(</span><span class="t">Stream</span> <span class="p">&amp;</span><span class="f">serial</span><span class="p">,</span> <span class="t">long</span> <span class="f">baud</span> <span class="p">=</span> <span class="n">9600</span><span class="p">);</span>

<span class="t">void</span> <span class="f">begin</span><span class="p">(</span><span class="t">long</span> <span class="f">baud</span> <span class="p">=</span> <span class="n">9600</span><span class="p">);</span>
<span class="t">void</span> <span class="f">setCRC</span><span class="p">(</span><span class="t">bool</span> <span class="f">enable</span><span class="p">);</span>              <span class="c">// default false</span>
<span class="t">void</span> <span class="f">setWaitForAck</span><span class="p">(</span><span class="t">bool</span> <span class="f">enable</span><span class="p">);</span>       <span class="c">// default true</span>
<span class="t">void</span> <span class="f">flushInput</span><span class="p">();</span>

<span class="t">static</span> <span class="t">const</span> <span class="t">char</span><span class="p">*</span> <span class="f">version</span><span class="p">();</span>          <span class="c">// "1.0.2"</span>
<span class="t">static</span> <span class="t">const</span> <span class="t">char</span><span class="p">*</span> <span class="f">author</span><span class="p">();</span>           <span class="c">// "Babatunde Tsh"</span>
</code></pre>

    <h3>7.2 Touch callbacks</h3>
<pre data-lang="cpp"><code><span class="k">typedef</span> <span class="t">void</span> <span class="p">(*</span><span class="t">DWINTouchCallback</span><span class="p">)(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">value</span><span class="p">);</span>

<span class="t">void</span> <span class="f">attachTouchCallback</span><span class="p">(</span><span class="t">DWINTouchCallback</span> <span class="f">cb</span><span class="p">);</span>
<span class="t">void</span> <span class="f">process</span><span class="p">();</span>                        <span class="c">// call from loop()</span>
<span class="t">inline</span> <span class="t">void</span> <span class="f">loop</span><span class="p">();</span>                    <span class="c">// alias</span>
</code></pre>
    <p>
      <code>process()</code> drains the RX buffer and fires the callback once per
      auto-uploaded <code>0x83</code> frame. The parser is persistent across
      calls, so partial frames spanning multiple <code>loop()</code> iterations
      are handled correctly.
    </p>
    <p><strong>Panel setup:</strong> every touch control must have its VP marked <strong>"Upload"</strong> in DGUS Tool.</p>

    <h3>7.3 Register access</h3>
<pre data-lang="cpp"><code><span class="t">bool</span>    <span class="f">writeRegister</span><span class="p">(</span><span class="t">uint8_t</span> <span class="f">page</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">reg</span><span class="p">,</span>
                      <span class="t">const</span> <span class="t">uint8_t</span> <span class="p">*</span><span class="f">data</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">len</span><span class="p">);</span>
<span class="t">bool</span>    <span class="f">writeRegister</span><span class="p">(</span><span class="t">uint8_t</span> <span class="f">page</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">reg</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">value</span><span class="p">);</span>
<span class="t">uint8_t</span> <span class="f">readRegister</span><span class="p">(</span><span class="t">uint8_t</span> <span class="f">page</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">reg</span><span class="p">,</span>
                     <span class="t">uint8_t</span> <span class="f">len</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="p">*</span><span class="f">out</span><span class="p">);</span>
</code></pre>

    <table>
      <thead><tr><th>Common register</th><th>Page</th><th>Reg</th><th>Purpose</th></tr></thead>
      <tbody>
        <tr><td>Backlight</td><td><code>0x00</code></td><td><code>0x01</code></td><td>0 = off, 1..64 = brightness</td></tr>
        <tr><td>Buzzer / loudness</td><td><code>0x00</code></td><td><code>0x02</code></td><td>0 = off, 1..64 = duty</td></tr>
        <tr><td>RTC read</td><td><code>0x00</code></td><td><code>0x10</code></td><td>7 BCD bytes <code>YY MM DD HH MM SS WK</code></td></tr>
        <tr><td>RTC write</td><td><code>0x00</code></td><td><code>0x9C</code></td><td>same layout</td></tr>
      </tbody>
    </table>

    <h3>7.4 VP access</h3>
<pre data-lang="cpp"><code><span class="t">bool</span>     <span class="f">writeVP</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">const</span> <span class="t">uint16_t</span> <span class="p">*</span><span class="f">data</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">len</span><span class="p">);</span>
<span class="t">bool</span>     <span class="f">writeVP</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">value</span><span class="p">);</span>
<span class="t">uint16_t</span> <span class="f">readVP</span> <span class="p">(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">len</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="p">*</span><span class="f">out</span><span class="p">);</span>
</code></pre>
    <p>
      <code>writeVP()</code> chunks internally into frames of ≤120 words, so any
      length up to 65535 words is safe. A single call may produce several DWIN
      frames transparently.
    </p>

    <h3>7.5 High-level helpers</h3>
<pre data-lang="cpp"><code><span class="t">bool</span> <span class="f">setBacklight</span><span class="p">(</span><span class="t">uint8_t</span> <span class="f">level</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">setPage</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">page</span><span class="p">);</span>                        <span class="c">// VP 0x0084</span>
<span class="t">bool</span> <span class="f">writeString</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">const</span> <span class="t">char</span> <span class="p">*</span><span class="f">str</span><span class="p">);</span>     <span class="c">// ASCII, NUL-padded</span>
<span class="t">bool</span> <span class="f">writeNumber</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">int32_t</span>  <span class="f">value</span><span class="p">);</span>      <span class="c">// 32-bit signed, 2 words</span>
<span class="t">bool</span> <span class="f">writeNumber</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">uint32_t</span> <span class="f">value</span><span class="p">);</span>      <span class="c">// 32-bit unsigned, 2 words</span>
<span class="t">bool</span> <span class="f">writeFloat</span> <span class="p">(</span><span class="t">uint16_t</span> <span class="f">vp</span><span class="p">,</span> <span class="t">float</span>    <span class="f">value</span><span class="p">);</span>      <span class="c">// IEEE-754, 2 words</span>
</code></pre>

    <h3>7.6 Text colors</h3>
<pre data-lang="cpp"><code><span class="t">bool</span> <span class="f">setTextColor</span>   <span class="p">(</span><span class="t">uint16_t</span> <span class="f">colorVp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">color565</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">setTextColorRGB</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">colorVp</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">r</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">g</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">b</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">setTextColor565</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">colorVp</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">r5</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">g6</span><span class="p">,</span> <span class="t">uint8_t</span> <span class="f">b5</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">writeStringColored</span><span class="p">(</span><span class="t">uint16_t</span> <span class="f">strVp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">colorVp</span><span class="p">,</span>
                        <span class="t">const</span> <span class="t">char</span> <span class="p">*</span><span class="f">str</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">color565</span><span class="p">);</span>
<span class="t">void</span> <span class="f">fadeTextColor</span>  <span class="p">(</span><span class="t">uint16_t</span> <span class="f">colorVp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">from</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">to</span><span class="p">,</span>
                     <span class="t">uint16_t</span> <span class="f">durationMs</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">steps</span> <span class="p">=</span> <span class="n">16</span><span class="p">);</span>
</code></pre>
    <p>
      Each Text Display control needs a <strong>color source VP</strong> assigned
      in DGUS Tool. Write an RGB565 word to that VP to change the color at runtime.
    </p>

    <h3>7.7 Curves</h3>
<pre data-lang="cpp"><code><span class="t">bool</span> <span class="f">curveAddPoint</span>   <span class="p">(</span><span class="t">uint16_t</span> <span class="f">curveVp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">value</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">curveAddPoint8</span>  <span class="p">(</span><span class="t">uint16_t</span> <span class="f">curveVp</span><span class="p">,</span> <span class="t">uint8_t</span>  <span class="f">value</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">curveAddPoints</span>  <span class="p">(</span><span class="t">uint16_t</span> <span class="f">curveVp</span><span class="p">,</span> <span class="t">const</span> <span class="t">uint16_t</span> <span class="p">*</span><span class="f">values</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">count</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">curveAddPoints8</span> <span class="p">(</span><span class="t">uint16_t</span> <span class="f">curveVp</span><span class="p">,</span> <span class="t">const</span> <span class="t">uint8_t</span>  <span class="p">*</span><span class="f">values</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">count</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">curveClear</span>      <span class="p">(</span><span class="t">uint16_t</span> <span class="f">curveVp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">pointCount</span><span class="p">);</span>
<span class="t">bool</span> <span class="f">curveSetRange</span>   <span class="p">(</span><span class="t">uint16_t</span> <span class="f">minVp</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">maxVp</span><span class="p">,</span>
                      <span class="t">uint16_t</span> <span class="f">minValue</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">maxValue</span><span class="p">);</span>
</code></pre>
    <p>Real-time scroll (<code>0x84</code>) — send one 3-byte frame per point per channel:</p>
<pre data-lang="cpp"><code><span class="t">void</span> <span class="f">plotRealTime</span><span class="p">(</span><span class="t">uint8_t</span> <span class="f">channel</span><span class="p">,</span> <span class="t">uint16_t</span> <span class="f">value</span><span class="p">)</span> <span class="p">{</span>
  <span class="t">uint8_t</span> <span class="f">payload</span><span class="p">[</span><span class="n">3</span><span class="p">]</span> <span class="p">=</span> <span class="p">{</span>
    <span class="f">channel</span><span class="p">,</span>
    <span class="p">(</span><span class="t">uint8_t</span><span class="p">)(</span><span class="f">value</span> <span class="p">&gt;&gt;</span> <span class="n">8</span><span class="p">),</span>
    <span class="p">(</span><span class="t">uint8_t</span><span class="p">)(</span><span class="f">value</span> <span class="p">&amp;</span> <span class="n">0xFF</span><span class="p">)</span>
  <span class="p">};</span>
  <span class="f">dwin</span><span class="p">.</span><span class="f">sendFrame</span><span class="p">(</span><span class="n">0x84</span><span class="p">,</span> <span class="f">payload</span><span class="p">,</span> <span class="n">3</span><span class="p">);</span>
<span class="p">}</span>
</code></pre>

    <div class="callout warn">
      <span class="callout-icon">⚠</span>
      <p>
        <strong><code>0x84</code> ≠ <code>0x82</code>.</strong><br>
        <code>0x84</code> plots on a <strong>channel</strong> (0–7).<br>
        <code>0x82</code> writes a <strong>word to a VP</strong>.<br>
        They are <strong>not</strong> interchangeable.
      </p>
    </div>

    <h3>7.8 Color constants</h3>
    <table>
      <thead><tr><th>Macro</th><th>RGB565</th><th></th><th>Macro</th><th>RGB565</th></tr></thead>
      <tbody>
        <tr><td><code>DWIN_BLACK</code></td><td><code>0x0000</code></td><td></td><td><code>DWIN_ORANGE</code></td><td><code>0xFD20</code></td></tr>
        <tr><td><code>DWIN_WHITE</code></td><td><code>0xFFFF</code></td><td></td><td><code>DWIN_GRAY</code></td><td><code>0x8410</code></td></tr>
        <tr><td><code>DWIN_RED</code></td><td><code>0xF800</code></td><td></td><td><code>DWIN_LIGHTGRAY</code></td><td><code>0xC618</code></td></tr>
        <tr><td><code>DWIN_GREEN</code></td><td><code>0x07E0</code></td><td></td><td><code>DWIN_DARKGRAY</code></td><td><code>0x4208</code></td></tr>
        <tr><td><code>DWIN_BLUE</code></td><td><code>0x001F</code></td><td></td><td><code>DWIN_BROWN</code></td><td><code>0xA145</code></td></tr>
        <tr><td><code>DWIN_YELLOW</code></td><td><code>0xFFE0</code></td><td></td><td><code>DWIN_PINK</code></td><td><code>0xF81F</code></td></tr>
        <tr><td><code>DWIN_CYAN</code></td><td><code>0x07FF</code></td><td></td><td><code>DWIN_PURPLE</code></td><td><code>0x781F</code></td></tr>
        <tr><td><code>DWIN_MAGENTA</code></td><td><code>0xF81F</code></td><td></td><td><code>DWIN_LIME</code></td><td><code>0x07E0</code></td></tr>
        <tr><td></td><td></td><td></td><td><code>DWIN_NAVY</code></td><td><code>0x000F</code></td></tr>
        <tr><td></td><td></td><td></td><td><code>DWIN_TEAL</code></td><td><code>0x0410</code></td></tr>
        <tr><td></td><td></td><td></td><td><code>DWIN_GOLD</code></td><td><code>0xFEA0</code></td></tr>
        <tr><td></td><td></td><td></td><td><code>DWIN_SILVER</code></td><td><code>0xC618</code></td></tr>
      </tbody>
    </table>
    <p>Convert 8-bit RGB on the fly:</p>
<pre data-lang="cpp"><code><span class="t">uint16_t</span> <span class="f">c</span>  <span class="p">=</span> <span class="m">DWIN_RGB565</span><span class="p">(</span><span class="n">255</span><span class="p">,</span> <span class="n">128</span><span class="p">,</span> <span class="n">0</span><span class="p">);</span>       <span class="c">// orange</span>
<span class="t">uint16_t</span> <span class="f">cr</span> <span class="p">=</span> <span class="m">DWIN_RGB565_RAW</span><span class="p">(</span><span class="n">31</span><span class="p">,</span> <span class="n">32</span><span class="p">,</span> <span class="n">0</span><span class="p">);</span>     <span class="c">// same, raw 5/6/5</span>
</code></pre>

    <!-- ============ 8. DWIN_CURVE ============ -->
    <h2 id="curve">8. DWIN_Curve helper <a href="#curve" class="anchor">#</a></h2>
    <p>
      Maintains a <strong>rolling window</strong> of samples on the Arduino side
      and redraws the whole window to a data VP. Use this for
      <strong>static / buffer</strong> curves.
    </p>

<pre data-lang="cpp"><code><span class="t">DWIN_Curve</span> <span class="f">curve</span><span class="p">(</span><span class="f">dwin</span><span class="p">,</span> <span class="f">curveVp</span><span class="p">,</span> <span class="f">maxPoints</span><span class="p">);</span>

<span class="f">curve</span><span class="p">.</span><span class="f">begin</span><span class="p">();</span>                     <span class="c">// malloc — call once in setup()</span>
<span class="f">curve</span><span class="p">.</span><span class="f">push</span><span class="p">(</span><span class="f">value</span><span class="p">);</span>                 <span class="c">// append a point</span>
<span class="f">curve</span><span class="p">.</span><span class="f">setAutoRedraw</span><span class="p">(</span><span class="t">true</span><span class="p">|</span><span class="t">false</span><span class="p">);</span>   <span class="c">// see table below</span>
<span class="f">curve</span><span class="p">.</span><span class="f">redraw</span><span class="p">();</span>                    <span class="c">// force full window redraw</span>
<span class="f">curve</span><span class="p">.</span><span class="f">clear</span><span class="p">();</span>                     <span class="c">// zero the curve</span>

<span class="f">curve</span><span class="p">.</span><span class="f">count</span><span class="p">();</span> <span class="f">curve</span><span class="p">.</span><span class="f">point</span><span class="p">(</span><span class="f">i</span><span class="p">);</span>
<span class="f">curve</span><span class="p">.</span><span class="f">minValue</span><span class="p">();</span> <span class="f">curve</span><span class="p">.</span><span class="f">maxValue</span><span class="p">();</span>
</code></pre>

    <table>
      <thead><tr><th>Method</th><th>Behaviour</th></tr></thead>
      <tbody>
        <tr><td><code>setAutoRedraw(true)</code></td><td>Full window redrawn on every <code>push()</code> — <strong>buffer mode</strong></td></tr>
        <tr><td><code>setAutoRedraw(false)</code></td><td>Only the new point is sent — <strong>real-time mode</strong></td></tr>
      </tbody>
    </table>
    <p>
      The helper also tracks min/max so you can auto-scale the panel's Y-axis
      via <code>curveSetRange()</code>.
    </p>

    <!-- ============ 9. PROTOCOL ============ -->
    <h2 id="protocol">9. Protocol reference <a href="#protocol" class="anchor">#</a></h2>

    <h3>9.1 Frame layout</h3>
<pre class="tree"><code>┌────┬────┬──────┬─────┬────────────┬───────┐
│5Ah │A5h │ Byte │ Cmd │   Payload  │ CRC16 │
│    │    │Count │     │  (0..N)    │ opt.  │
└────┴────┴──────┴─────┴────────────┴───────┘
              │
              └── = 1 (cmd) + payload [+2 if CRC]
</code></pre>

    <h3>9.2 Commands</h3>
    <table>
      <thead><tr><th>Cmd</th><th>Name</th><th>Payload</th><th>Response</th></tr></thead>
      <tbody>
        <tr><td><code>0x80</code></td><td>Write register</td><td><code>page reg data…</code></td><td><code>"OK"</code> / <code>"NG"</code></td></tr>
        <tr><td><code>0x81</code></td><td>Read register</td><td><code>page reg N</code></td><td><code>page reg N data…</code></td></tr>
        <tr><td><code>0x82</code></td><td>Write VP</td><td><code>vpH vpL nH nL data…</code></td><td><code>"OK"</code> / <code>"NG"</code></td></tr>
        <tr><td><code>0x83</code></td><td>Read VP</td><td><code>vpH vpL nH nL</code></td><td><code>vpH vpL nH nL data…</code></td></tr>
        <tr><td><code>0x84</code></td><td>Write curve</td><td><code>channel vH vL</code></td><td>— (fire-and-forget)</td></tr>
      </tbody>
    </table>

    <h3>9.3 Common VPs</h3>
    <table>
      <thead><tr><th>VP</th><th>Purpose</th></tr></thead>
      <tbody>
        <tr><td><code>0x0008</code></td><td>NOR flash read/write command (<code>NOR_FLASH_RW_CMD</code>)</td></tr>
        <tr><td><code>0x0084</code> / <code>0x0085</code></td><td>Page / pre-loaded image switch (<code>0x5A01</code>, ID)</td></tr>
        <tr><td><code>0x0016</code></td><td>Default touch report (if not using callback)</td></tr>
        <tr><td><code>0x0080</code></td><td>System reset</td></tr>
        <tr><td><code>0x00E0</code></td><td>Current page (read back)</td></tr>
      </tbody>
    </table>

    <h3>9.4 Touch auto-upload</h3>
    <p>When a touch control's VP is marked <strong>"Upload"</strong>, the panel pushes:</p>
<pre class="tree"><code>5A A5 06 83 &lt;VPH&gt; &lt;VPL&gt; 02 &lt;VALH&gt; &lt;VALL&gt;
         ↑  ↑            ↑  ↑
        cmd VP           1-byte length  value
</code></pre>
    <p>
      <code>dispatchFrame()</code> also accepts the standard <strong>read-response</strong>
      form (<code>5A A5 08 83 &lt;VP&gt; &lt;N=00 02&gt; &lt;VAL&gt;</code>), so DGUS I and T5L
      variants both work without configuration changes.
    </p>

    <h3>9.5 NOR flash interface (VP <code>0x0008</code>)</h3>
    <p>Passed as a 4-word command:</p>
<pre class="tree"><code>Word 0 (D7)   : Mode – 0x5A = read, 0xA5 = write
Word 1 (D6:4) : Flash address (18-bit, even)
Word 2 (D3:2) : Variable-space address (even)
Word 3 (D1:0) : Length in words (even)
</code></pre>
    <p>The operation is complete when the <strong>high byte</strong> of VP <code>0x0008</code> clears to <code>0x00</code>.</p>

    <!-- ============ 10. EXAMPLES ============ -->
    <h2 id="examples">10. Examples <a href="#examples" class="anchor">#</a></h2>
    <p>All sketches live in <code>examples/</code> and share the same structure:</p>
    <ul>
      <li>A <strong>CONFIGURATION</strong> block at the top holds every tunable constant (VPs, baud, pins, timings).</li>
      <li>A <code>setup()</code> initialises the panel and any hardware.</li>
      <li>A <code>loop()</code> that calls <code>dwin.process()</code> every iteration.</li>
    </ul>

    <h3>10.1 Basic I/O &amp; UI</h3>

    <div class="cards">
      <div class="card" id="ex-sendtext">
        <h4>SendText</h4>
        <p>Write ASCII string, 32-bit int, float, and colored text to text VPs. Rolling millisecond counter updates first VP every second.</p>
      </div>
      <div class="card" id="ex-receive">
        <h4>ReceiveFromLcdToSerial</h4>
        <p>Forwards every touch event to the serial console via callback.</p>
      </div>
      <div class="card" id="ex-switch">
        <h4>SwitchPage</h4>
        <p>Cycles pages 0→1→2→3 every three seconds using <code>VP 0x0084</code>.</p>
      </div>
      <div class="card" id="ex-register">
        <h4>WriteReadRegister</h4>
        <p>Writes and reads back backlight, buzzer, and RTC block. Prints PASS/FAIL per round-trip.</p>
      </div>
      <div class="card" id="ex-password">
        <h4>WriteReadPassword</h4>
        <p>Stores a password string in the panel's on-chip NOR flash and reads it back.</p>
      </div>
      <div class="card" id="ex-led">
        <h4>LedControl</h4>
        <p>Toggles 4 physical LEDs from panel buttons; mirrors each LED state to an on-screen icon.</p>
      </div>
      <div class="card" id="ex-showicon">
        <h4>ShowIcon</h4>
        <p>Cycles 4 icons every second via a variable frame index VP.</p>
      </div>
      <div class="card" id="ex-anim">
        <h4>IconAnimation</h4>
        <p>Starts/stops an animation icon every four seconds; stop frame at <code>DESC_PTR + 0x06</code>.</p>
      </div>
    </div>

    <h3>10.2 Text input</h3>
    <div class="cards">
      <div class="card" id="ex-textin">
        <h4>TextInput</h4>
        <p>Reads a string committed on the on-screen keyboard. Decodes 2-chars-per-word ASCII.</p>
      </div>
      <div class="card" id="ex-keyboard">
        <h4>KeyboardInput</h4>
        <p>Detects keyboard open/close via a "typing flag" VP; commits on close.</p>
      </div>
      <div class="card" id="ex-qr">
        <h4>QRcodeScannerToLCD</h4>
        <p>Reads a serial QR/barcode scanner and forwards the decoded string to a text VP.</p>
      </div>
    </div>

    <h3>10.3 System</h3>
    <div class="cards">
      <div class="card" id="ex-rtc">
        <h4>SetReadRTC</h4>
        <p>Writes a timestamp to the hardware RTC and reads it back, printing the decoded result.</p>
      </div>
      <div class="card" id="ex-buzzer">
        <h4>BuzzerLoudness</h4>
        <p>Ramps the buzzer from 8 to 64 over ~1 second every five seconds.</p>
      </div>
    </div>

    <h3>10.4 Curves</h3>
    <div class="cards">
      <div class="card" id="ex-singlecurve">
        <h4>SingleCurvePlotTimeBase</h4>
        <p>One curve with a runtime-adjustable time base (5 ms – 1000 ms) via two panel touch buttons.</p>
      </div>
      <div class="card" id="ex-multicurve">
        <h4>MultiCurvePlot</h4>
        <p>4 curves in static buffer mode. Waveforms: sine, cosine, AM-modulated sine, square.</p>
      </div>
      <div class="card" id="ex-multirt">
        <h4>MultiCurveRealTime</h4>
        <p>Same 4 waveforms plotted via real-time <code>0x84</code> channel command — ~10 bytes/cycle.</p>
      </div>
      <div class="card" id="ex-mixed">
        <h4>MultiCurveMixed</h4>
        <p>2 static + 2 real-time curves side-by-side. Best of both worlds.</p>
      </div>
      <div class="card" id="ex-dashboard">
        <h4>MultiCurveDashboard</h4>
        <p>4 static curves + live labels + value-band color cues + Y-axis auto-scaling.</p>
      </div>
    </div>

    <h3>10.5 Images &amp; video</h3>
    <div class="cards">
      <div class="card" id="ex-showimage">
        <h4>ShowImageById</h4>
        <p>Displays a pre-loaded ICL image by ID via <code>VP 0x0084 / 0x0085</code>.</p>
      </div>
      <div class="card" id="ex-streamimage">
        <h4>StreamImage</h4>
        <p>Procedurally generates an RGB565 test pattern (160×120) into an Image Display control.</p>
      </div>
      <div class="card" id="ex-raw">
        <h4>StreamRawImageToPanel</h4>
        <p>Streams a raw RGB565 <code>.bin</code> from SD. Fastest path for pre-rendered images.</p>
      </div>
      <div class="card" id="ex-sdjpeg">
        <h4>SDcardStreamImage</h4>
        <p>Streams a JPEG from SD via the JPEG streaming handshake (CTRL / LEN / DATA VPs).</p>
      </div>
      <div class="card" id="ex-sdvideo">
        <h4>StreamVideoFromSD</h4>
        <p>Plays a sequence of JPEG frames (<code>/vid/f0000.jpg</code>, …) as video; loops back on end.</p>
      </div>
      <div class="card" id="ex-esp32">
        <h4>StreamFromServerESP32</h4>
        <p>ESP32 fetches a JPEG from HTTP (<code>image.php?id=1</code>) and forwards to JPEG streaming VPs.</p>
      </div>
      <div class="card" id="ex-tinygsm">
        <h4>StreamFromServerTinyGSM</h4>
        <p>Same as above but over cellular (SIM800, SIM7000) using TinyGSM.</p>
      </div>
      <div class="card" id="ex-php">
        <h4>StreamVideoFromPHPServer</h4>
        <p>Consumes a multipart MJPEG stream from PHP (<code>mjpeg.php</code>) and forwards each frame.</p>
      </div>
      <div class="card" id="ex-camera">
        <h4>StreamCameraToDwinLcd</h4>
        <p>ESP32-CAM captures QVGA JPEG frames and forwards them to the panel. No network required.</p>
      </div>
    </div>

    <h3>10.6 Extra libraries by example</h3>
    <table>
      <thead><tr><th>Example</th><th>Additional library</th></tr></thead>
      <tbody>
        <tr><td><code>SDcardStreamImage</code>, <code>StreamRawImageToPanel</code>, <code>StreamVideoFromSD</code></td><td><code>SD</code>, <code>SPI</code> (bundled with IDE)</td></tr>
        <tr><td><code>StreamFromServerESP32</code>, <code>StreamVideoFromPHPServer</code></td><td><code>WiFi</code>, <code>HTTPClient</code> (ESP32)</td></tr>
        <tr><td><code>StreamFromServerTinyGSM</code></td><td><code>TinyGSM</code></td></tr>
        <tr><td><code>StreamCameraToDwinLcd</code></td><td><code>esp32-camera</code></td></tr>
      </tbody>
    </table>

    <h3>10.7 Complete example list</h3>
<pre class="tree"><code><span class="folder">examples/</span>
├── SendText/
├── ReceiveFromLcdToSerial/
├── SwitchPage/
├── WriteReadRegister/
├── WriteReadPassword/
├── LedControl/
├── SDcardStreamImage/
├── SetReadRTC/
├── ShowImageById/
├── SingleCurvePlotTimeBase/
├── StreamFromServerESP32/
├── StreamFromServerTinyGSM/
├── StreamImage/
├── StreamRawImageToPanel/
├── StreamVideoFromPHPServer/
├── StreamCameraToDwinLcd/
├── BuzzerLoudness/
├── QRcodeScannerToLCD/
├── ShowIcon/
├── IconAnimation/
├── TextInput/
├── KeyboardInput/
├── StreamVideoFromSD/
├── MultiCurvePlot/
├── MultiCurveRealTime/
├── MultiCurveMixed/
└── MultiCurveDashboard/
</code></pre>

    <!-- ============ 11. AUTHOR PROTECTION ============ -->
    <h2 id="author">11. Author protection <a href="#author" class="anchor">#</a></h2>
    <p>
      Starting with <strong>v1.0.2</strong>, the library performs a
      <strong>runtime integrity check on its own author string</strong>.
    </p>

    <p><strong>In <code>DWIN_LCD.h</code>:</strong></p>
<pre data-lang="cpp"><code><span class="p">#</span><span class="k">define</span> <span class="m">DWIN_LCD_AUTHOR</span>            <span class="s">"Babatunde Tsh"</span>
<span class="p">#</span><span class="k">define</span> <span class="m">DWIN_AUTHOR_EXPECTED_CRC</span>   <span class="n">0x21A5</span>
<span class="p">#</span><span class="k">define</span> <span class="m">DWIN_AUTHOR_EXPECTED_LEN</span>   <span class="n">17</span>
</code></pre>

    <p><strong>In <code>DWIN_LCD.cpp</code></strong> — at the top of the constructor:</p>
<pre data-lang="cpp"><code><span class="k">if</span> <span class="p">(</span><span class="f">crc16</span><span class="p">((</span><span class="t">const</span> <span class="t">uint8_t</span> <span class="p">*)</span><span class="m">DWIN_LCD_AUTHOR</span><span class="p">,</span> <span class="m">DWIN_AUTHOR_EXPECTED_LEN</span><span class="p">)</span>
        <span class="p">!=</span> <span class="m">DWIN_AUTHOR_EXPECTED_CRC</span><span class="p">)</span> <span class="p">{</span>
    <span class="k">for</span> <span class="p">(;;)</span> <span class="p">{</span> <span class="f">delay</span><span class="p">(</span><span class="n">1000</span><span class="p">);</span> <span class="p">}</span>   <span class="c">// library refuses to work</span>
<span class="p">}</span>
</code></pre>

    <h3>What this means in practice</h3>
    <table>
      <thead><tr><th>Scenario</th><th>Outcome</th></tr></thead>
      <tbody>
        <tr><td>Unmodified library</td><td>CRC = <code>0x21A5</code> ✓ — normal operation</td></tr>
        <tr><td><code>DWIN_LCD_AUTHOR</code> changed</td><td>CRC ≠ <code>0x21A5</code> — board <strong>hangs in the constructor</strong> before <code>setup()</code> runs</td></tr>
        <tr><td>Both author &amp; CRC changed</td><td>Build passes — the guard is bypassed (source is visible)</td></tr>
      </tbody>
    </table>

    <div class="callout ok">
      <span class="callout-icon">✓</span>
      <p>The check costs one 17-byte CRC at startup — <strong>zero runtime overhead</strong> after the constructor.</p>
    </div>

    <h3>Verify the CRC manually</h3>
<pre data-lang="cpp"><code><span class="t">uint16_t</span> <span class="f">actual</span> <span class="p">=</span> <span class="f">dwin</span><span class="p">.</span><span class="f">crc16</span><span class="p">((</span><span class="t">const</span> <span class="t">uint8_t</span><span class="p">*)</span><span class="m">DWIN_LCD_AUTHOR</span><span class="p">,</span> <span class="n">17</span><span class="p">);</span>
<span class="f">Serial</span><span class="p">.</span><span class="f">printf</span><span class="p">(</span><span class="s">"Author CRC: 0x%04X (expected 0x21A5)\n"</span><span class="p">,</span> <span class="f">actual</span><span class="p">);</span>
</code></pre>
    <p>
      <em>(<code>crc16</code> is <code>private</code> in the current build — if you
      need to call it from a sketch, add <code>friend class YourSketchClass;</code>
      or make it <code>public</code>.)</em>
    </p>
    <p>
      The value <code>0x21A5</code> was computed with the same
      <strong>CRC-16/CCITT-FALSE</strong> routine (poly <code>0x1021</code>,
      init <code>0xFFFF</code>) used by the protocol layer.
    </p>

    <!-- ============ 12. PHP ============ -->
    <h2 id="php">12. PHP server files <a href="#php" class="anchor">#</a></h2>
    <p>
      Place these in <code>/var/www/html/dwin/</code> on a web server reachable
      from the ESP32 or modem.
    </p>

    <h3>image.php — serve one JPEG by ID</h3>
<pre data-lang="php"><code><span class="p">&lt;?php</span>
<span class="f">$id</span>   <span class="p">=</span> <span class="f">isset</span><span class="p">(</span><span class="f">$_GET</span><span class="p">[</span><span class="s">'id'</span><span class="p">])</span> <span class="p">?</span> <span class="p">(</span><span class="t">int</span><span class="p">)</span><span class="f">$_GET</span><span class="p">[</span><span class="s">'id'</span><span class="p">]</span> <span class="p">:</span> <span class="n">1</span><span class="p">;</span>
<span class="f">$file</span> <span class="p">=</span> <span class="m">__DIR__</span> <span class="p">.</span> <span class="s">"/images/img{$id}.jpg"</span><span class="p">;</span>
<span class="k">if</span> <span class="p">(!</span><span class="f">is_file</span><span class="p">(</span><span class="f">$file</span><span class="p">))</span> <span class="p">{</span> <span class="f">http_response_code</span><span class="p">(</span><span class="n">404</span><span class="p">);</span> <span class="k">exit</span><span class="p">;</span> <span class="p">}</span>
<span class="f">header</span><span class="p">(</span><span class="s">'Content-Type: image/jpeg'</span><span class="p">);</span>
<span class="f">header</span><span class="p">(</span><span class="s">'Content-Length: '</span> <span class="p">.</span> <span class="f">filesize</span><span class="p">(</span><span class="f">$file</span><span class="p">));</span>
<span class="f">header</span><span class="p">(</span><span class="s">'Cache-Control: no-cache'</span><span class="p">);</span>
<span class="f">readfile</span><span class="p">(</span><span class="f">$file</span><span class="p">);</span>
</code></pre>

    <h3>mjpeg.php — multipart MJPEG stream</h3>
<pre data-lang="php"><code><span class="p">&lt;?php</span>
<span class="f">$dir</span>      <span class="p">=</span> <span class="m">__DIR__</span> <span class="p">.</span> <span class="s">'/frames'</span><span class="p">;</span>
<span class="f">$boundary</span> <span class="p">=</span> <span class="s">'dwinframe'</span><span class="p">;</span>
<span class="f">header</span><span class="p">(</span><span class="s">'Content-Type: multipart/x-mixed-replace; boundary='</span> <span class="p">.</span> <span class="f">$boundary</span><span class="p">);</span>
<span class="f">header</span><span class="p">(</span><span class="s">'Cache-Control: no-cache'</span><span class="p">);</span>
<span class="f">header</span><span class="p">(</span><span class="s">'Connection: close'</span><span class="p">);</span>
<span class="f">set_time_limit</span><span class="p">(</span><span class="n">0</span><span class="p">);</span>
<span class="k">while</span> <span class="p">(</span><span class="f">ob_get_level</span><span class="p">()</span> <span class="p">&gt;</span> <span class="n">0</span><span class="p">)</span> <span class="p">@</span><span class="f">ob_end_flush</span><span class="p">();</span>
<span class="p">@</span><span class="f">ob_implicit_flush</span><span class="p">(</span><span class="t">true</span><span class="p">);</span>

<span class="k">while</span> <span class="p">(</span><span class="t">true</span><span class="p">)</span> <span class="p">{</span>
    <span class="f">$files</span> <span class="p">=</span> <span class="f">glob</span><span class="p">(</span><span class="f">$dir</span> <span class="p">.</span> <span class="s">'/*.jpg'</span><span class="p">);</span>
    <span class="k">if</span> <span class="p">(!</span><span class="f">$files</span><span class="p">)</span> <span class="p">{</span> <span class="f">usleep</span><span class="p">(</span><span class="n">100000</span><span class="p">);</span> <span class="k">continue</span><span class="p">;</span> <span class="p">}</span>
    <span class="f">sort</span><span class="p">(</span><span class="f">$files</span><span class="p">);</span>
    <span class="k">foreach</span> <span class="p">(</span><span class="f">$files</span> <span class="k">as</span> <span class="f">$f</span><span class="p">)</span> <span class="p">{</span>
        <span class="f">$data</span> <span class="p">=</span> <span class="p">@</span><span class="f">file_get_contents</span><span class="p">(</span><span class="f">$f</span><span class="p">);</span>
        <span class="k">if</span> <span class="p">(</span><span class="f">$data</span> <span class="p">===</span> <span class="t">false</span><span class="p">)</span> <span class="k">continue</span><span class="p">;</span>
        <span class="k">echo</span> <span class="s">"--{$boundary}\r\n"</span><span class="p">;</span>
        <span class="k">echo</span> <span class="s">"Content-Type: image/jpeg\r\n"</span><span class="p">;</span>
        <span class="k">echo</span> <span class="s">"Content-Length: "</span> <span class="p">.</span> <span class="f">strlen</span><span class="p">(</span><span class="f">$data</span><span class="p">)</span> <span class="p">.</span> <span class="s">"\r\n\r\n"</span><span class="p">;</span>
        <span class="k">echo</span> <span class="f">$data</span> <span class="p">.</span> <span class="s">"\r\n"</span><span class="p">;</span>
        <span class="p">@</span><span class="f">flush</span><span class="p">();</span>
        <span class="f">usleep</span><span class="p">(</span><span class="n">100000</span><span class="p">);</span>
    <span class="p">}</span>
<span class="p">}</span>
</code></pre>

    <h3>upload.php — accept a frame via POST</h3>
<pre data-lang="php"><code><span class="p">&lt;?php</span>
<span class="f">$dir</span> <span class="p">=</span> <span class="m">__DIR__</span> <span class="p">.</span> <span class="s">'/frames'</span><span class="p">;</span>
<span class="k">if</span> <span class="p">(!</span><span class="f">is_dir</span><span class="p">(</span><span class="f">$dir</span><span class="p">))</span> <span class="p">@</span><span class="f">mkdir</span><span class="p">(</span><span class="f">$dir</span><span class="p">,</span> <span class="n">0777</span><span class="p">,</span> <span class="t">true</span><span class="p">);</span>
<span class="k">if</span> <span class="p">(</span><span class="f">$_SERVER</span><span class="p">[</span><span class="s">'REQUEST_METHOD'</span><span class="p">]</span> <span class="p">===</span> <span class="s">'POST'</span> <span class="p">&amp;&amp;</span> <span class="f">isset</span><span class="p">(</span><span class="f">$_FILES</span><span class="p">[</span><span class="s">'frame'</span><span class="p">]))</span> <span class="p">{</span>
    <span class="f">$tmp</span> <span class="p">=</span> <span class="f">$_FILES</span><span class="p">[</span><span class="s">'frame'</span><span class="p">][</span><span class="s">'tmp_name'</span><span class="p">];</span>
    <span class="k">if</span> <span class="p">(</span><span class="f">is_uploaded_file</span><span class="p">(</span><span class="f">$tmp</span><span class="p">)</span> <span class="p">&amp;&amp;</span> <span class="p">@</span><span class="f">exif_imagetype</span><span class="p">(</span><span class="f">$tmp</span><span class="p">)</span> <span class="p">===</span> <span class="m">IMAGETYPE_JPEG</span><span class="p">)</span> <span class="p">{</span>
        <span class="f">$name</span> <span class="p">=</span> <span class="f">sprintf</span><span class="p">(</span><span class="s">'%s/f%010d.jpg'</span><span class="p">,</span> <span class="f">$dir</span><span class="p">,</span> <span class="p">(</span><span class="t">int</span><span class="p">)</span><span class="f">round</span><span class="p">(</span><span class="f">microtime</span><span class="p">(</span><span class="t">true</span><span class="p">)</span> <span class="p">*</span> <span class="n">1000</span><span class="p">));</span>
        <span class="k">if</span> <span class="p">(</span><span class="f">move_uploaded_file</span><span class="p">(</span><span class="f">$tmp</span><span class="p">,</span> <span class="f">$name</span><span class="p">))</span> <span class="p">{</span>
            <span class="f">$files</span> <span class="p">=</span> <span class="f">glob</span><span class="p">(</span><span class="f">$dir</span> <span class="p">.</span> <span class="s">'/*.jpg'</span><span class="p">);</span>
            <span class="f">sort</span><span class="p">(</span><span class="f">$files</span><span class="p">);</span>
            <span class="k">while</span> <span class="p">(</span><span class="f">count</span><span class="p">(</span><span class="f">$files</span><span class="p">)</span> <span class="p">&gt;</span> <span class="n">30</span><span class="p">)</span> <span class="p">@</span><span class="f">unlink</span><span class="p">(</span><span class="f">array_shift</span><span class="p">(</span><span class="f">$files</span><span class="p">));</span>
            <span class="k">echo</span> <span class="s">"OK"</span><span class="p">;</span> <span class="k">exit</span><span class="p">;</span>
        <span class="p">}</span>
    <span class="p">}</span>
<span class="p">}</span>
<span class="f">http_response_code</span><span class="p">(</span><span class="n">400</span><span class="p">);</span> <span class="k">echo</span> <span class="s">"Bad request"</span><span class="p">;</span>
</code></pre>

    <h3>Generate frames from an MP4</h3>
<pre data-lang="bash"><code><span class="f">ffmpeg</span> <span class="p">-</span>i input.mp4 <span class="p">-</span>vf fps<span class="p">=</span>10 <span class="p">-</span>q:v <span class="n">5</span> /var/www/html/dwin/frames/f%06d.jpg
</code></pre>

    <!-- ============ 13. TROUBLESHOOTING ============ -->
    <h2 id="troubleshooting">13. Troubleshooting <a href="#troubleshooting" class="anchor">#</a></h2>

    <h3>Panel doesn't respond at all</h3>
    <ul>
      <li><strong>Baud mismatch</strong> — confirm panel UART2 baud (<em>System Para</em>) matches <code>DWIN_BAUD</code>.</li>
      <li><strong>TX/RX not crossed</strong> — swap them.</li>
      <li><strong>No common GND</strong> — add it.</li>
      <li><strong>CRC mismatch</strong> — set <code>dwin.setCRC(true)</code> if the panel requires CRC, or disable it in DGUS Tool.</li>
      <li><strong>Wrong UART</strong> — some panels use UART4 for Modbus, UART2/3 for DGUS.</li>
      <li><strong>ESP32 pin conflict</strong> — pass RX/TX pins explicitly to <code>Serial2.begin()</code>.</li>
    </ul>

    <h3>Touch events never fire</h3>
    <ul>
      <li>Touch control's VP is <strong>not marked "Upload"</strong> in DGUS Tool.</li>
      <li><code>dwin.process()</code> is not called from <code>loop()</code>.</li>
      <li>Panel and MCU on different baud rates.</li>
      <li>Wrong VP — double-check the touch control's variable pointer.</li>
    </ul>

    <h3>Curves stay flat</h3>
    <ul>
      <li><strong><code>0x84</code> payload missing channel byte</strong> — must be 3 bytes <code>{ch, vH, vL}</code>.</li>
      <li>Curve control in <strong>Buffer</strong> mode but sketch sends <code>0x84</code> — switch panel control to Real-time <strong>or</strong> use <code>writeVP()</code> / <code>DWIN_Curve</code>.</li>
      <li>Curve control in <strong>Real-time</strong> mode but sketch uses <code>writeVP()</code> — use <code>plotRealTime()</code> instead.</li>
      <li>Y range not set — configure in DGUS Tool or call <code>curveSetRange()</code>.</li>
    </ul>

    <h3>JPEG stream shows garbage or nothing</h3>
    <ul>
      <li>Handshake VP block not configured as <strong>JPEG streaming</strong> in DGUS Tool.</li>
      <li>Length value wrong — must be <strong>bytes</strong> (≤ <code>0xFFFF</code>), not words.</li>
      <li>Baud too slow — use <strong>≥ 921600</strong>.</li>
      <li>Image invalid — verify it starts <code>FF D8</code> and ends <code>FF D9</code>.</li>
    </ul>

    <h3>Flash read/write fails</h3>
    <ul>
      <li>Flash address must be <strong>even</strong> and outside the GUI/OS region.</li>
      <li>Length must be <strong>even</strong> and &gt; 0.</li>
      <li>Poll VP <code>0x0008</code> until the high byte clears before assuming done.</li>
      <li>Flash has finite erase cycles — don't rewrite the same page more than ~10,000 times.</li>
    </ul>

    <h3>LEDs don't toggle from panel buttons</h3>
    <ul>
      <li>Touch button's VP is <strong>not marked "Upload"</strong>.</li>
      <li>VP in the sketch doesn't match the button's variable pointer.</li>
      <li><code>dwin.process()</code> not called from <code>loop()</code>.</li>
      <li>LED wired without a series resistor.</li>
    </ul>

    <h3><code>writeVP()</code> returns false</h3>
    <ul>
      <li>Panel didn't reply <code>"OK"</code> within 200 ms. Try <code>dwin.setWaitForAck(false)</code>.</li>
      <li>CRC mismatch — if <code>setCRC(true)</code> is on, panel must also have CRC enabled.</li>
    </ul>

    <h3>Board hangs silently after upload</h3>
    <ul>
      <li><strong>Author string was changed</strong> — the library's CRC guard has fired. Restore <code>DWIN_LCD_AUTHOR</code> to <code>"Babatunde Tsh"</code> (see <a href="#author">§11</a>).</li>
    </ul>

    <!-- ============ 14. LICENSE ============ -->
    <h2 id="license">14. License <a href="#license" class="anchor">#</a></h2>
    <p><strong>MIT License</strong></p>
    <p>Copyright © 2026 <strong>Babatunde Tsh</strong></p>
    <p>
      Permission is hereby granted, free of charge, to any person obtaining a
      copy of this software and associated documentation files (the
      "Software"), to deal in the Software without restriction, including
      without limitation the rights to use, copy, modify, merge, publish,
      distribute, sublicense, and/or sell copies of the Software, and to
      permit persons to whom the Software is furnished to do so, subject to
      the following conditions:
    </p>
    <p>
      The above copyright notice and this permission notice shall be included
      in all copies or substantial portions of the Software.
    </p>
    <p>
      <strong>THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
      EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
      MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
      IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
      CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
      TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
      SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.</strong>
    </p>

    <hr>
    <p style="text-align:center; color: var(--fg-dim); font-size: 13px; margin-top: 48px;">
      <strong>DWIN_LCD v1.0.2</strong> — build HMI dashboards in minutes, not days.<br>
      © 2026 Babatunde Tsh · MIT License
    </p>

  </main>
</div>

<button class="to-top" id="toTop" aria-label="Back to top">↑</button>

<script>
  // ---------- Scroll-to-top button ----------
  const toTop = document.getElementById('toTop');
  window.addEventListener('scroll', () => {
    toTop.classList.toggle('visible', window.scrollY > 400);
  });
  toTop.addEventListener('click', () => {
    window.scrollTo({ top: 0, behavior: 'smooth' });
  });

  // ---------- Highlight active TOC link ----------
  const tocLinks = document.querySelectorAll('aside.toc a[href^="#"]');
  const headings = Array.from(document.querySelectorAll('h2[id], h3[id]'));

  function updateActiveTOC() {
    const y = window.scrollY + 120;
    let current = null;
    for (const h of headings) {
      if (h.offsetTop <= y) current = h.id;
      else break;
    }
    tocLinks.forEach(a => {
      const id = a.getAttribute('href').slice(1);
      a.classList.toggle('active', id === current);
    });
  }
  window.addEventListener('scroll', updateActiveTOC);
  updateActiveTOC();
</script>

</body>
</html>
