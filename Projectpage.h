// To create literal strings stored in flash memory enclose your HTML code between 
// F(R"=====( HTML code here )=====");
// If you have 1 reading then you probably have 2 literal strings
// If you have 2 readings then you probably have 3 literal strings etc.
//= F(R"=====(<!DOCTYPE html>  ............................)=====")
String homePagePart1 = F(R"=====(<!DOCTYPE html>
<html lang="en" > <!-- Needed for Screenreaders !-->
<head>
<!-- UTF-8 character set covers most characters in the world -->
  <meta charset="utf-8">
  <!-- Make page respond to screen size !-->
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
 
<!--Include a Title. Used by Search Engines -->
<title>The Sentinel Monitor</title>

<style>

body {
  font-family: Arial;
  background: #101820;
  color: white;
  text-align: center;
  margin: 20px;
}

h1 {
  color: #00c8ff;
}

.card {
  background: #1e2935;
  padding: 20px;
  margin: 15px auto;
  border-radius: 12px;
  max-width: 400px;
}

button {
  padding: 15px;
  margin: 10px;
  border: none;
  border-radius: 8px;
  font-size: 16px;
  cursor: pointer;
}

.arm {
  background: #22c55e;
}

.disarm {
  background: #ef4444;
  color: white;
}

#alarm {
  font-size: 22px;
  font-weight: bold;
}

</style>
</head>

<body>

<h1>SENTINEL</h1>
<p>Smart Door Monitor</p>

<div class="card">
<h2>System</h2>
<p id="armed">Loading...</p>

<button class="arm" onclick="fetch('/arm')">ARM</button>
<button class="disarm" onclick="fetch('/disarm')">DISARM</button>
</div>

<div class="card">
<h2>Door</h2>
<p id="door">Loading...</p>
</div>

<div class="card">
<h2>Motion</h2>
<p id="motion">Loading...</p>
</div>

<div class="card">
<h2>Vibration</h2>
<p id="vibration">Loading...</p>
</div>

<div class="card">
<h2>Alarm</h2>
<p id="alarm">Loading...</p>
</div>

<script>

function updateStatus() {

  fetch('/status')
  .then(response => response.json())
  .then(data => {

    document.getElementById('armed').innerHTML =
      data.armed ? "ARMED" : "DISARMED";

    document.getElementById('door').innerHTML =
      data.door ? "OPEN" : "CLOSED";

    document.getElementById('motion').innerHTML =
      data.motion ? "MOTION DETECTED" : "NO MOTION";

    document.getElementById('vibration').innerHTML =
      data.vibration ? "VIBRATION DETECTED" : "NO VIBRATION";

    document.getElementById('alarm').innerHTML =
      data.alarm ? "ALARM ACTIVE" : "NORMAL";

  });

}

setInterval(updateStatus, 1000);
updateStatus();

</script>

</body>
</html>)=====");
