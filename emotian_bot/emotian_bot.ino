#include<Adafruit_NeoPixel.h>
#include<WiFi.h>
#include<WebServer.h>


WebServer server(80);
Adafruit_NeoPixel matrix(64,7,NEO_GRB + NEO_KHZ800);

bool flag = false;


void home() {
  String s = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 LED MATRIX</title>

<style>
body {
  background: #151515;
  color: white;
  font-family: Arial;
  text-align: center;
}

.matrix {
  display: grid;
  grid-template-columns: repeat(8, 1fr);
  gap: 6px;
  max-width: 360px;
  margin: 20px auto;
}

.matrix button {
  aspect-ratio: 1;
  background: #333;
  color: white;
  border: none;
  border-radius: 6px;
  font-size: 15px;
}

input {
  width: 65px;
  padding: 10px;
  margin: 5px;
  border-radius: 5px;
  border: none;
}

.sleep {
  background: #0000FF;
  color: white;
  padding: 12px 35px;
  border: none;
  border-radius: 8px;
  margin-top: 15px;
  font-size: 16px;
}
.clear {
  background: #e53935;
  color: white;
  padding: 12px 35px;
  border: none;
  border-radius: 8px;
  margin-top: 15px;
  font-size: 16px;
}


#result {
  font-size: 20px;
  color: #00ff99;
}
</style>
</head>

<body>

<h2>ESP32 LED MATRIX 8x8</h2>

<div class="matrix" id="matrix"></div>

<h3>RGB COLOR</h3>

<input type="number" id="r" placeholder="R" min="0" max="255">
<input type="number" id="g" placeholder="G" min="0" max="255">
<input type="number" id="b" placeholder="B" min="0" max="255">

<br>

<button class="clear" onclick="clearMatrix()">CLEAR</button>
<br>

<button class="sleep" onclick="sleepMode()">sleep</button>

<p id="result">LED: none</p>

<script>
const matrix = document.getElementById("matrix");

for(let i = 0; i < 64; i++) {
  let btn = document.createElement("button");
  btn.innerText = i;

  btn.onclick = function() {
    let r = Number(document.getElementById("r").value);
    let g = Number(document.getElementById("g").value);
    let b = Number(document.getElementById("b").value);

    if (
      document.getElementById("r").value === "" ||
      document.getElementById("g").value === "" ||
      document.getElementById("b").value === "" ||
      [r,g,b].some(v => !Number.isInteger(v) || v < 0 || v > 255)
    ) {
      alert("Enter RGB values from 0 to 255!");
      return;
    }

    btn.style.background = `rgb(${r},${g},${b})`;

    document.getElementById("result").innerText =
      `LED: ${i} | RGB: ${r}, ${g}, ${b}`;

    fetch(`/set?led=${i}&r=${r}&g=${g}&b=${b}`);
  };

  matrix.appendChild(btn);
}

function clearMatrix() {
  fetch("/clear");

  document.querySelectorAll(".matrix button").forEach(btn => {
    btn.style.background = "#333";
  });

  document.getElementById("result").innerText = "Matrix cleared";
}
function sleepMode() {
  fetch("/sleep");

  document.querySelectorAll(".matrix button").forEach(btn => {
    btn.style.background = "#333";
  });

  document.getElementById("result").innerText = "sleeping";
}
</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", s);
}


void PixelInfo(){

   if(server.hasArg("r") && server.hasArg("g") && server.hasArg("b") && server.hasArg("led") ){

      matrix.setPixelColor(server.arg("led").toInt(), matrix.Color(server.arg("r").toInt(),server.arg("g").toInt(),server.arg("b").toInt()));
       matrix.show();

   }
   server.send(200, "text/plain", "OK");

}

void sleepMode(){
   matrix.clear();
  matrix.show();

  for(int i = 0 ;i< 18 ; i++){

      matrix.setPixelColor(i,matrix.Color(0,0,255));

    }
     for(int i = 16 ;i< 48 ; i+=10){

      matrix.setPixelColor(i,matrix.Color(0,0,255));
      matrix.setPixelColor(i+1,matrix.Color(0,0,255));

    }
     for(int i = 48 ;i< 64 ; i++){

      matrix.setPixelColor(i,matrix.Color(0,0,255));

    }



      matrix.show();
      matrix.clear();
      server.send(200,"text/plain","ok");
}


void clearMatrix(){
  matrix.clear();
  matrix.show();
  server.send(200,"text/plain", "ok");
}


void happy(){
  for(int k = 0; k < 8; k++){
    int eyes =  16;

  for(int i = 0; i < 2; i++){
    matrix.setPixelColor(eyes,matrix.Color(200,200,200));
    eyes-=7;
    matrix.setPixelColor(eyes,matrix.Color(200,200,200));
    eyes+=1;
    matrix.setPixelColor(eyes,matrix.Color(200,200,200));
    eyes+=9;
    matrix.setPixelColor(eyes,matrix.Color(200,200,200));
    eyes+=1;
  }

  matrix.show();
  matrix.clear();

   delay(200);
  matrix.clear();
  matrix.show();
  eyes = 32;
  for(int i = 0; i < 2; i++){

    matrix.setPixelColor(eyes,matrix.Color(200,200,200));
    eyes-=7;
    matrix.setPixelColor(eyes,matrix.Color(200,200,200));
    eyes+=1;
    matrix.setPixelColor(eyes,matrix.Color(200,200,200));
    eyes+=9;
    matrix.setPixelColor(eyes,matrix.Color(200,200,200));
    eyes+=1;
  }
  matrix.show();
  matrix.clear();
  delay(200);
  }

   matrix.clear();
  matrix.show();
}


void sad_eyes(){
  int j = 16;
   for(int i = 0; i < 2; i++){
    matrix.setPixelColor(j,matrix.Color(200,200,200));
    j+=9;
    matrix.setPixelColor(j,matrix.Color(200,200,200));
    j+=1;
    matrix.setPixelColor(j,matrix.Color(200,200,200));
    j-=7;
    matrix.setPixelColor(j,matrix.Color(200,200,200));
    j+=1;
  }
}

void cry(){
  
  for(int k = 0; k < 8; k++){

  sad_eyes();

  int wather = 33;
  //first part
  for(int j = 0; j < 4; j++){

    for(int i = 0; i < 2; i++){

    matrix.setPixelColor(wather,matrix.Color(0,0,200)); 
    ++wather;
    
   }

  wather+=2;
    
   }
   matrix.show();
   delay(200);
  
  matrix.clear();
  matrix.show();




// second part

 sad_eyes();
   for(int j = 0; j < 4; j++){

    for(int i = 0; i < 2; i++){

    matrix.setPixelColor(wather,matrix.Color(0,0,200)); 
    ++wather;
    
   }

  wather+=2;
    
   }
   

  matrix.show();
  matrix.clear();
  delay(200);
  }

   matrix.clear();
  matrix.show();
}


void setup() {
  matrix.begin();
  matrix.setBrightness(20);
  matrix.clear();
   Serial.begin(115200);
   pinMode(36,INPUT);
   pinMode(35,INPUT);
   pinMode(3,INPUT);



  WiFi.softAP("leds", "12345678");
  server.on("/",home);
  server.on("/set", PixelInfo);
  server.on("/clear", clearMatrix);
  server.on("/sleep",sleepMode);
 server.begin();
 
}




void loop() {
 
  bool sensor1 = digitalRead(3);
  bool sensor2 = digitalRead(35);
  bool sensor3 = digitalRead(36);

  Serial.print("S1: ");
  Serial.print(sensor1);

  Serial.print(" | S2: ");
  Serial.print(sensor2);

  Serial.print(" | S3: ");
  Serial.println(sensor3);

  delay(200);

 



  if( !flag ){
  for(int i = 0 ; i< 64 ;i++){

    matrix.setPixelColor(i,matrix.Color(157,157,157));
    matrix.show();
    delay(100);

  }
  flag = true;
  }


  int count = sensor1 + sensor2 + sensor3;

  if (count >= 2) {
    happy();
  }
  else if (count == 1) {
    delay(20);


  sensor1 = digitalRead(3);
  sensor2 = digitalRead(35);
  sensor3 = digitalRead(36);

  count = sensor1 + sensor2 + sensor3;

  if (count >= 2) {
    happy();
  }
  else if (count <= 1) {
    cry();
  }
    
  }



  server.handleClient();


}
  

