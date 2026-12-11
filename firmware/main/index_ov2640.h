/*
 * primary HTML for the OV2640 camera module
 */

const uint8_t index_ov2640_html[] = R"=====(
<!doctype html>
<html lang="de">
  <head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width,initial-scale=1">
    <title>openUC2 Mikroskop</title>
    <link rel="icon" type="image/png" sizes="32x32" href="/favicon-32x32.png">
    <link rel="icon" type="image/png" sizes="16x16" href="/favicon-16x16.png">
    <link rel="stylesheet" type="text/css" href="/style.css">
    <style>
      @media (min-width: 800px) and (orientation:landscape) {
        #content {
          display:flex;
          flex-wrap: nowrap;
          align-items: stretch
        }
      }
    </style>
  </head>

  <body>
    <section class="main">
      <div id="logo">
        <label for="nav-toggle-cb" id="nav-toggle" style="float:left;">&#9776;&nbsp;&nbsp;Einstellungen&nbsp;&nbsp;&nbsp;&nbsp;</label>
        <button id="swap-viewer" style="float:left;" title="Zur einfachen Ansicht wechseln">Einfach</button>
        <button id="get-still" style="float:left;">Foto</button>
        <button id="send-github" style="float:left;">An GitHub</button>
        <img alt="ImJoy" src="https://ij.imjoy.io/assets/badge/open-in-imagej-js-badge.svg" style="float:left;" /></a></span>
        <button id="send-imjoy" style="float:left;">An ImJoy</button>
        <button id="toggle-stream" style="float:left;" class="hidden">Stream starten</button>
        <div id="wait-settings" style="float:left;" class="loader" title="Kameraeinstellungen werden geladen"></div>
      </div>
      <div id="content">
        <div class="hidden" id="sidebar">
          <input type="checkbox" id="nav-toggle-cb" checked="checked">
            <nav id="menu">
              <div class="input-group hidden" id="lamp-group" title="LED-Beleuchtung.&#013;&#013;Achtung:&#013;Eingebaute LEDs können sehr hell sein! Nicht direkt in die LED schauen.&#013;Auf hohen Stufen kann die LED viel Strom ziehen, Bildfehler verursachen, das WLAN stören oder die Kamera durch Unterspannung neu starten lassen.">
                <label for="lamp">Licht</label>
                <div class="range-min">Aus</div>
                <input type="range" id="lamp" min="0" max="100" value="0" class="default-action">
                <div class="range-max"><span style="font-size: 125%;">&#9888;</span>Max.</div>
              </div>
              <div class="input-group hidden" id="pwm-group" title="PWM-Wert.&#013;&#013;Achtung:&#013;Steuert ein externes Bauteil an Pin 12, z. B. eine PWM-Linse oder eine Pumpe.">
                <label for="pwm">PWM</label>
                <div class="range-min">Aus</div>
                <input type="range" id="pwm" min="0" max="512" value="0" class="default-action">
                <div class="range-max"><span style="font-size: 125%;">&#9888;</span>Max.</div>
              </div>
              <div class="input-group hidden" id="neopixel-group" title="Neopixel-Wert.&#013;&#013;Achtung:&#013;Steuert einen externen Neopixel an Pin 12.">
                <label for="neopixel">Neopixel</label>
                <div class="range-min">Aus</div>
                <input type="range" id="neopixel" min="0" max="255" value="0" class="default-action">
                <div class="range-max"><span style="font-size: 125%;">&#9888;</span>Max.</div>
              </div>
              <div class="input-group hidden" id="timelapseInterval-group" title="Intervall für Zeitraffer.&#013;&#013;Hinweis:&#013;Wert für fortlaufende Aufnahmen wählen. 0 = kein Intervall.">
                <label for="timelapseInterval">Zeitraffer-Intervall (s)</label>
                <input type="range" id="timelapseInterval" min="0" max="600" value="0" class="default-action" oninput="document.getElementById('valTimelapse').innerHTML = this.value" />
                <div>
                  <label id="valTimelapse"></label>
                </div>
              </div>     
              <div class="input-group" id="timelapse-group">
                <label for="isTimelapse">Zeitraffer aktiv</label>
                <div class="switch">
                  <input id="isTimelapse" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="isTimelapse"></label>
                </div>
              </div>              
                <div class="input-group" id="framesize-group" title="Kameraauflösung&#013;Höhere Auflösung = weniger Bilder pro Sekunde">
                <label for="framesize">Auflösung</label>
                <select id="framesize" class="default-action">
                  <option value="13">UXGA (1600x1200)</option>
                  <option value="12">SXGA (1280x1024)</option>
                  <option value="11">HD (1280x720)</option>
                  <option value="10">XGA (1024x768)</option>
                  <option value="9">SVGA (800x600)</option>
                  <option value="8">VGA (640x480)</option>
                  <option value="7">HVGA (480x320)</option>
                  <option value="6">CIF (400x296)</option>
                  <option value="5">QVGA (320x240)</option>
                  <option value="3">HQVGA (240x176)</option>
                  <option value="1">QQVGA (160x120)</option>
                  <option value="0">THUMB (96x96)</option>
                </select>
              </div>
              <div class="input-group" id="quality-group" title="Bild- und Streamqualität&#013;Höhere Qualität = weniger Bilder pro Sekunde">
                <label for="quality">Qualität</label>
                <div class="range-min">Niedrig</div>
                <!-- Note; the following element is 'flipped' in CSS so that it slides from High to Low
                     As a result the 'min' and 'max' values are reversed here too -->
                <input type="range" id="quality" min="6" max="63" value="10" class="default-action">
                <div class="range-max">Hoch</div>
              </div>
              <div class="input-group" id="set-xclk-group" title="Taktfrequenz des Kamerabusses&#013;Ein höherer Wert erhöht Bildrate und Aufnahmegeschwindigkeit.&#013;&#013;Zu hohe Werte führen zu Bildfehlern oder unvollständigen Bildern.&#013;Der passende Wert ist je nach Board verschieden, günstige Boards brauchen meist niedrigere Werte.">
                 <label for="set-xclk">XCLK</label>
                 <div class="text">
                    <input id="xclk" type="number" min="2" max="32" size="3" step="1" class="default-action">
                    <div class="range-max">MHz</div>
                  </div>
              </div>
              <div class="input-group" id="brightness-group">
                <label for="brightness">Helligkeit</label>
                <div class="range-min">-2</div>
                <input type="range" id="brightness" min="-2" max="2" value="0" class="default-action">
                <div class="range-max">2</div>
              </div>
              <div class="input-group" id="contrast-group">
                <label for="contrast">Kontrast</label>
                <div class="range-min">-2</div>
                <input type="range" id="contrast" min="-2" max="2" value="0" class="default-action">
                <div class="range-max">2</div>
              </div>
              <div class="input-group" id="saturation-group">
                <label for="saturation">Sättigung</label>
                <div class="range-min">-2</div>
                <input type="range" id="saturation" min="-2" max="2" value="0" class="default-action">
                <div class="range-max">2</div>
              </div>
              <div class="input-group" id="special_effect-group">
                <label for="special_effect">Effekt</label>
                <select id="special_effect" class="default-action">
                  <option value="0" selected="selected">Kein Effekt</option>
                  <option value="1">Negativ</option>
                  <option value="2">Graustufen</option>
                  <option value="3">Rotstich</option>
                  <option value="4">Grünstich</option>
                  <option value="5">Blaustich</option>
                  <option value="6">Sepia</option>
                </select>
              </div>
              <div class="input-group" id="awb-group">
                <label for="awb">Autom. Weissabgleich</label>
                <div class="switch">
                  <input id="awb" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="awb"></label>
                </div>
              </div>
              <div class="input-group" id="awb_gain-group">
                <label for="awb_gain">Weissabgleich-Verstärkung</label>
                <div class="switch">
                  <input id="awb_gain" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="awb_gain"></label>
                </div>
              </div>
              <div class="input-group" id="wb_mode-group">
                <label for="wb_mode">Weissabgleich-Modus</label>
                <select id="wb_mode" class="default-action">
                  <option value="0" selected="selected">Auto</option>
                  <option value="1">Sonnig</option>
                  <option value="2">Bewölkt</option>
                  <option value="3">Büro</option>
                  <option value="4">Zuhause</option>
                </select>
              </div>
              <div class="input-group" id="aec-group">
                <label for="aec">Autom. Belichtung (Sensor)</label>
                <div class="switch">
                  <input id="aec" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="aec"></label>
                </div>
              </div>
              <div class="input-group" id="aec2-group">
                <label for="aec2">Autom. Belichtung (DSP)</label>
                <div class="switch">
                  <input id="aec2" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="aec2"></label>
                </div>
              </div>
              <div class="input-group" id="ae_level-group">
                <label for="ae_level">Belichtungskorrektur</label>
                <div class="range-min">-2</div>
                <input type="range" id="ae_level" min="-2" max="2" value="0" class="default-action">
                <div class="range-max">2</div>
              </div>
              <div class="input-group" id="aec_value-group">
                <label for="aec_value">Belichtungszeit</label>
                <div class="range-min">0</div>
                <input type="range" id="aec_value" min="0" max="1200" value="204" class="default-action">
                <div class="range-max">1200</div>
              </div>
              <div class="input-group" id="agc-group">
                <label for="agc">Autom. Verstärkung</label>
                <div class="switch">
                  <input id="agc" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="agc"></label>
                </div>
              </div>
              <div class="input-group hidden" id="agc_gain-group">
                <label for="agc_gain">Verstärkung</label>
                <div class="range-min">1x</div>
                <input type="range" id="agc_gain" min="0" max="30" value="5" class="default-action">
                <div class="range-max">31x</div>
              </div>
              <div class="input-group" id="gainceiling-group">
                <label for="gainceiling">Max. Verstärkung</label>
                <div class="range-min">2x</div>
                <input type="range" id="gainceiling" min="0" max="6" value="0" class="default-action">
                <div class="range-max">128x</div>
              </div>
              <div class="input-group" id="bpc-group">
                <label for="bpc" title="Black Pixel Correction">Schwarzpixel-Korrektur</label>
                <div class="switch">
                  <input id="bpc" type="checkbox" class="default-action">
                  <label class="slider" for="bpc"></label>
                </div>
              </div>
              <div class="input-group" id="wpc-group">
                <label for="wpc" title="White Pixel Correction">Weisspixel-Korrektur</label>
                <div class="switch">
                  <input id="wpc" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="wpc"></label>
                </div>
              </div>
              <div class="input-group" id="raw_gma-group">
                <label for="raw_gma">Gamma-Korrektur</label>
                <div class="switch">
                  <input id="raw_gma" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="raw_gma"></label>
                </div>
              </div>
              <div class="input-group" id="lenc-group">
                <label for="lenc">Linsenkorrektur</label>
                <div class="switch">
                  <input id="lenc" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="lenc"></label>
                </div>
              </div>
              <div class="input-group" id="hmirror-group">
                <label for="hmirror">Horizontal spiegeln</label>
                <div class="switch">
                  <input id="hmirror" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="hmirror"></label>
                </div>
              </div>
              <div class="input-group" id="vflip-group">
                <label for="vflip">Vertikal spiegeln</label>
                <div class="switch">
                  <input id="vflip" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="vflip"></label>
                </div>
              </div>
              <div class="input-group" id="rotate-group">
                <label for="rotate">Im Browser drehen</label>
                <select id="rotate" class="default-action">
                  <option value="90">90&deg; (rechts)</option>
                  <option value="0" selected="selected">0&deg; (keine)</option>
                  <option value="-90">-90&deg; (links)</option>
                </select>
              </div>
              <div class="input-group" id="dcw-group">
                <label for="dcw" title="DCW (Downsize EN)">Verkleinerung (DCW)</label>
                <div class="switch">
                  <input id="dcw" type="checkbox" class="default-action" checked="checked">
                  <label class="slider" for="dcw"></label>
                </div>
              </div>
              <div class="input-group" id="colorbar-group">
                <label for="colorbar">Testbild</label>
                <div class="switch">
                  <input id="colorbar" type="checkbox" class="default-action">
                  <label class="slider" for="colorbar"></label>
                </div>
              </div>
              <div class="input-group" id="min_frame_time-group" title="Minimale Bilddauer&#013;Höhere Werte senken die Bildrate.&#013;Sorgt für einen ruhigeren Stream und entlastet WLAN und Browser.">
                <label for="min_frame_time">Bildraten-Begrenzung</label>
                <select id="min_frame_time" class="default-action">
                  <option value="3333">3.3s  (0.3fps)</option>
                  <option value="2000">2s    (0.5fps)</option>
                  <option value="1000">1s    (1fps)</option>
                  <option value="500">500ms (2fps)</option>
                  <option value="333">333ms (3fps)</option>
                  <option value="200">200ms (5fps)</option>
                  <option value="100">100ms (10fps)</option>
                  <option value="50">50ms (20fps)</option>
                  <option value="0" selected="selected">Aus</option>
                </select>
              </div>
              <div class="input-group" id="preferences-group">
                <label for="prefs" style="line-height: 2em;">System</label>
                <button id="reboot" title="Kameramodul neu starten">Neustart</button>
              </div>
              <div class="input-group" id="focus-group">
                <label for="FocusSettings" style="line-height: 2em;">Fokus bewegen</label>
                <button id="mFocusUp" title="Fokus +">Fokus +</button>
                <button id="mFocusDown" title="Fokus −">Fokus −</button>
                <button id="mAutoFocus" title="Autofokus">Autofokus</button>
              </div>
              <div class="input-group" id="focus-group">
                <label for="FocusSettings" style="line-height: 2em;">Fokus (Schieber)</label>
                <input type="range" id="focusSlider" min="-500" max="500" step="50" value="0">
                <span id="sliderValue">0</span>
              </div>
              <div class="input-group" id="pump-group">
                  <label for="pumpSpeed" style="line-height: 2em;">Pumpengeschwindigkeit</label>
                  <input type="number" id="pumpSpeed" name="pumpSpeed" min="-1000" max="1000" step="1">
                  <button id="startPump" title="Start">Start</button>
                  <button id="stopPump" title="Stopp">Stopp</button>
              </div>
              <div class="input-group" id="cam_name-group">
                <label for="cam_name">
                <a href="/dump" title="Systeminfo" target="_blank">Name</a></label>
                <div id="cam_name" class="default-action"></div>
              </div>
              <div class="input-group" id="sd_card-group">
                <label for="sd_card">
                <a href="/dump" title="Systeminfo" target="_blank">SD-Karte:</a></label>
                <div id="sd_card" class="default-action"></div>
              </div>
              <div class="input-group" id="images_served-group">
                <label for="images_served">
                <a href="/dump" title="Systeminfo" target="_blank">Ausgelieferte Bilder</a></label>
                <div id="images_served" class="default-action"></div>
              </div>              
              <div class="input-group" id="code_ver-group">
                <label for="code_ver">
                <a href="https://github.com/easytarget/esp32-cam-webserver"
                  title="ESP32-Cam-Webserver auf GitHub" target="_blank">Firmware</a></label>
                <div id="code_ver" class="default-action"></div>
              </div>                       
              <div class="input-group hidden" id="stream-group">
                <label for="stream_url" id="stream_link">Stream</label>
                <div id="stream_url" class="default-action">Unbekannt</div>             
               <div id="window-container"></div>
              <div id="menu-container"></div>
           </div>             
            </nav>
        </div>
        <figure>
          <div id="stream-container" class="image-container hidden">
            <div class="close close-rot-none" id="close-stream">×</div>
            <img id="stream" src="">
          </div>
        </figure>
      </div>
    </section>
  </body>

  <script>
  document.addEventListener('DOMContentLoaded', function (event) {
    var baseHost = document.location.origin;
    var streamURL = 'Undefined';
    var viewerURL = 'Undefined';

    const header = document.getElementById('logo')
    const settings = document.getElementById('sidebar')
    const waitSettings = document.getElementById('wait-settings')
    const lampGroup = document.getElementById('lamp-group')
    const pwmGroup = document.getElementById('pwm-group')
    const neopixelGroup = document.getElementById('neopixel-group')
    const timelapseintervalGroup = document.getElementById('timelapseInterval-group')
    const streamGroup = document.getElementById('stream-group')
    const camName = document.getElementById('cam_name')
    const sdCard = document.getElementById('sd_card')
    const imagesServed = document.getElementById('images_served')
    const codeVer = document.getElementById('code_ver')
    const rotate = document.getElementById('rotate')
    const view = document.getElementById('stream')
    const viewContainer = document.getElementById('stream-container')
    const stillButton = document.getElementById('get-still')
    const galleryButton = document.getElementById('open-gallery')
    const githubButton = document.getElementById('send-github')
    const imjoyButton = document.getElementById('send-imjoy')
    const streamButton = document.getElementById('toggle-stream')
    const closeButton = document.getElementById('close-stream')
    const streamLink = document.getElementById('stream_link')
    const framesize = document.getElementById('framesize')
    const xclk = document.getElementById('xclk')
    const focusUp = document.getElementById('mFocusUp')
    const focusDown = document.getElementById('mFocusDown')
    const autoFocus = document.getElementById('mAutoFocus')
    const focusSlider = document.getElementById('focusSlider');
    const sliderValue = document.getElementById('sliderValue');

    const pumpSpeed = document.getElementById('pumpSpeed');
    const startPump = document.getElementById('startPump');
    const stopPump = document.getElementById('stopPump');

    const swapButton = document.getElementById('swap-viewer')
    const rebootButton = document.getElementById('reboot')
    const minFrameTime = document.getElementById('min_frame_time')

    const hide = el => {
      el.classList.add('hidden')
    }
    const show = el => {
      el.classList.remove('hidden')
    }

    const disable = el => {
      el.classList.add('disabled')
      el.disabled = true
    }

    const enable = el => {
      el.classList.remove('disabled')
      el.disabled = false
    }

    const updateValue = (el, value, updateRemote) => {
      updateRemote = updateRemote == null ? true : updateRemote
      let initialValue
      if (el.type === 'checkbox') {
        initialValue = el.checked
        value = !!value
        el.checked = value
      } else {
        initialValue = el.value
        el.value = value
      }

      if (updateRemote && initialValue !== value) {
        updateConfig(el);
      } else if(!updateRemote){
        if(el.id === "aec"){
          value ? hide(exposure) : show(exposure)
        } else if(el.id === "agc"){
          if (value) {
            show(gainCeiling)
            hide(agcGain)
          } else {
            hide(gainCeiling)
            show(agcGain)
          }
        } else if(el.id === "awb_gain"){
          value ? show(wb) : hide(wb)
        }  else if(el.id === "pwm"){
          if (value == -1) {
            hide(pwmGroup)
          } else {
            show(pwmGroup)
          }
          } 
          else if(el.id === "neopixel"){
          if (value == -1) {
            hide(neopixelGroup)
          } else {
            show(neopixelGroup)
          }
          } 
          else if(el.id === "timelapseInterval"){
            show(timelapseintervalGroup)
        }
         else if(el.id === "cam_name"){
          camName.innerHTML = value;
          window.document.title = value;
          console.log('Name set to: ' + value);
        } 
          else if(el.id === "sd_card"){
          sdCard.innerHTML = value;
          window.document.title = value;
          console.log('SDCard  set to: ' + value);
        } 
          else if(el.id === "images_served"){
          imagesServed.innerHTML = value;
          window.document.title = value;
          console.log('ImagesServed set to: ' + value);
        }         
          else if(el.id === "code_ver"){
          codeVer.innerHTML = value;
          console.log('Firmware Build: ' + value);
        } else if(el.id === "rotate"){
          rotate.value = value;
          applyRotation();
        } else if(el.id === "min_frame_time"){
          min_frame_time.value = value;
        } else if(el.id === "stream_url"){
          streamURL = value;
          viewerURL = value + 'view';
          stream_url.innerHTML = value;
          stream_link.setAttribute("title", `Separaten Stream-Viewer öffnen :: ${viewerURL}`);
          stream_link.style.textDecoration = "underline";
          stream_link.style.cursor = "pointer";
          streamButton.setAttribute("title", `Stream starten :: ${streamURL}`);
          show(streamGroup)
          console.log('Stream URL set to: ' + streamURL);
          console.log('Stream Viewer URL set to: ' + viewerURL);
        }
      }
    }

    var rangeUpdateScheduled = false
    var latestRangeConfig

    function updateRangeConfig (el) {
      latestRangeConfig = el
      if (!rangeUpdateScheduled) {
        rangeUpdateScheduled = true;
        setTimeout(function(){
          rangeUpdateScheduled = false
          updateConfig(latestRangeConfig)
        }, 150);
      }
    }

    function updateConfig (el) {
      let value
      switch (el.type) {
        case 'checkbox':
          value = el.checked ? 1 : 0
          break
        case 'range':
        case 'number':
        case 'select-one':
          value = el.value
          break
        case 'button':
          // split value after first ?
          value = el.value.split('?')[0]
        case 'submit':
          value = '1'
          break
        case 'text':
          value = el.value
          break
        default:
          return
      }

      const query = `${baseHost}/control?var=${el.id}&val=${value}`

      fetch(query)
        .then(response => {
          console.log(`request to ${query} finished, status: ${response.status}`)
        })
    }

    document
      .querySelectorAll('.close')
      .forEach(el => {
        el.onclick = () => {
          hide(el.parentNode)
        }
      })

    // read initial values
    fetch(`${baseHost}/status`)
      .then(function (response) {
        return response.json()
      })
      .then(function (state) {
        document
          .querySelectorAll('.default-action')
          .forEach(el => {
            updateValue(el, state[el.id], false)
          })
        hide(waitSettings);
        show(settings);
        show(streamButton);
        //startStream();
      })

    // Put some helpful text on the 'Still' button
    stillButton.setAttribute("title", `Foto aufnehmen :: ${baseHost}/capture`);
    githubButton.setAttribute("title", `Foto auf GitHub hochladen :: ${baseHost}/uploadgithub`);
    imjoyButton.setAttribute("title", `Foto an ImJoy senden :: ${baseHost}/uploadimjoy`);

    const stopStream = () => {
      window.stop();
      streamButton.innerHTML = 'Stream starten';
      streamButton.setAttribute("title", `Stream starten :: ${streamURL}`);
      hide(viewContainer);
    }

    const startStream = () => {
      view.src = streamURL;
      view.scrollIntoView(false);
      streamButton.innerHTML = 'Stream stoppen';
      streamButton.setAttribute("title", `Stream stoppen`);
      show(viewContainer);
    }

    const applyRotation = () => {
      rot = rotate.value;
      if (rot == -90) {
        viewContainer.style.transform = `rotate(-90deg)  translate(-100%)`;
        closeButton.classList.remove('close-rot-none');
        closeButton.classList.remove('close-rot-right');
        closeButton.classList.add('close-rot-left');
      } else if (rot == 90) {
        viewContainer.style.transform = `rotate(90deg) translate(0, -100%)`;
        closeButton.classList.remove('close-rot-left');
        closeButton.classList.remove('close-rot-none');
        closeButton.classList.add('close-rot-right');
      } else {
        viewContainer.style.transform = `rotate(0deg)`;
        closeButton.classList.remove('close-rot-left');
        closeButton.classList.remove('close-rot-right');
        closeButton.classList.add('close-rot-none');
      }
      console.log('Rotation ' + rot + ' applied');
    }

    // Attach actions to controls

    streamLink.onclick = () => {
      stopStream();
      window.open(viewerURL, "_blank");
    }

    stillButton.onclick = () => {
      stopStream();
      view.src = `${baseHost}/capture?_cb=${Date.now()}`;
      view.scrollIntoView(false);
      show(viewContainer);

      // Create a temporary link element
      const link = document.createElement('a');
      link.href = view.src;
      link.download = 'image.png';

      // Trigger the download
      link.click();
    }

    
    githubButton.onclick = () => {
      stopStream();
      view.src = `${baseHost}/capture?_cb=${Date.now()}`;
      view.scrollIntoView(false);
      show(viewContainer);
      fetch(`${baseHost}/uploadgithub`).then(function(response) {
      return response.json();
      }).then(function(data) {
        console.log(data);
      }).catch(function(err) {
        console.log('Fetch Error :-S', err);
      });
    }

    imjoyButton.onclick = () => {
      stopStream();
      view.src = `${baseHost}/capture?_cb=ImJoy`;
      view.scrollIntoView(false);
      show(viewContainer);
      sendToImageJ();
    }

    closeButton.onclick = () => {
      stopStream();
      hide(viewContainer);
    }

    streamButton.onclick = () => {
      const streamEnabled = streamButton.innerHTML === 'Stream stoppen'
      if (streamEnabled) {
        stopStream();
      } else {
        startStream();
      }
    }

    // Attach default on change action
    document
      .querySelectorAll('.default-action')
      .forEach(el => {
        el.onchange = () => updateConfig(el)
      })

    // Update range sliders as they are being moved
    document
      .querySelectorAll('input[type="range"]')
      .forEach(el => {
        el.oninput = () => updateRangeConfig(el)
      })

    // Custom actions
    // Gain
    const agc = document.getElementById('agc')
    const agcGain = document.getElementById('agc_gain-group')
    const gainCeiling = document.getElementById('gainceiling-group')
    agc.onchange = () => {
      updateConfig(agc)
      if (agc.checked) {
        show(gainCeiling)
        hide(agcGain)
      } else {
        hide(gainCeiling)
        show(agcGain)
      }
    }

    // Exposure
    const aec = document.getElementById('aec')
    const exposure = document.getElementById('aec_value-group')
    aec.onchange = () => {
      updateConfig(aec)
      aec.checked ? hide(exposure) : show(exposure)
    }

    // AWB
    const awb = document.getElementById('awb_gain')
    const wb = document.getElementById('wb_mode-group')
    awb.onchange = () => {
      updateConfig(awb)
      awb.checked ? show(wb) : hide(wb)
    }

    // Detection and framesize
    rotate.onchange = () => {
      applyRotation();
      updateConfig(rotate);
    }

    framesize.onchange = () => {
      updateConfig(framesize)
    }

    minFrameTime.onchange = () => {
      updateConfig(minFrameTime)
    }

  
    timelapseInterval.onchange = () => {
      const timelapseInterval = document.getElementById('timelapseInterval');
      valTimelapseLabel = document.getElementById('valTimelapse')
      valTimelapseLabel.innerHTML = timelapseInterval.value;
    }


    xclk.onchange = () => {
      console.log("xclk:" , xclk);
      updateConfig(xclk)
    }

    swapButton.onclick = () => {
      window.open('/?view=simple','_self');
    }

    focusUp.onclick = () => {
      updateConfig(focusUp);
    }
    focusDown.onclick = () => {
      updateConfig(focusDown);
    }
    startPump.onclick = () => {
      if (pumpSpeed.value == 0) {
        alert("Bitte zuerst die Pumpengeschwindigkeit einstellen!");
        return;
     }
     else{
      focusSlider.value = pumpSpeed.value      
      updateConfig(focusSlider);
     }
    }
    stopPump.onclick = () => {
      pumpSpeed.value = 0;
      focusSlider.value = 0;
      updateConfig(focusSlider);
    }
    autoFocus.onclick = () => {
      updateConfig(autoFocus);
    }
    focusSlider.addEventListener('input', () => {
      const value = focusSlider.value;
      sliderValue.innerText = value;
    });

    focusSlider.addEventListener('change', () => {
      // Snap the slider back to the center when released
      focusSlider.value = 0;
      sliderValue.innerText = '0';
      
      // Send the value to the server
      updateConfig(focusSlider);
    });

    rebootButton.onclick = () => {
      if (confirm("Kameramodul neu starten?")) {
        updateConfig(rebootButton);
        // Some sort of countdown here?
        hide(settings);
        hide(viewContainer);
        header.innerHTML = '<h1>Neustart läuft …</h1><hr>Die Seite lädt in 30 Sekunden neu.';
        setTimeout(function() {
          location.replace(document.URL);
        }, 30000);
      }
    }


  })

      loadImJoyBasicApp({
      process_url_query: true,
      show_window_title: false,
      show_progress_bar: true,
      show_empty_window: true,
      menu_style: { position: "absolute", right: 0, top: "2px" },
      window_style: { width: '100%', height: '100%' },
      main_container: null,
      menu_container: "menu-container",
      window_manager_container: "window-container",
      imjoy_api: {} // override some imjoy API functions here
  }).then(async app => {
      // get the api object from the root plugin
      const api = app.imjoy.api;
      // if you want to let users to load new plugins, add a menu item
      app.addMenuItem({
          label: "➕ Plugin laden",
          callback() {
              const uri = prompt(
                  `Bitte die URL eines ImJoy-Plugins eingeben`,
                  "https://github.com/imjoy-team/imjoy-plugins/blob/master/repository/ImageAnnotator.imjoy.html"
              );
              if (uri) app.loadPlugin(uri);
          },
      });

      window.sendToImageJ = async function () {
          const imageURL = document.location.origin
          const response = await fetch(`${imageURL}/capture?_cb=ImJoy`);
          const bytes = await response.arrayBuffer();
          // if you want a windows displayed in a draggable rezisable grid layout
          let ij = await api.getWindow("ImageJ.JS")
          if (!ij) {
              ij = await api.createWindow({
                  src: "https://ij.imjoy.io",
                  name: "ImageJ.JS",
                  fullscreen: true,
                  // window_id: "imagej-window", // if you want to display imagej in a specific window, place a div with this id in the html
              });
          }
          else {
              await ij.show();
          }
          // https://github.com/imjoy-team/imagej.js#viewimageimg_array-config
          await ij.viewImage(bytes, { name: 'image.jpeg' })
      }
    });
</script>
</html>)=====";

size_t index_ov2640_html_len = sizeof(index_ov2640_html)-1;
