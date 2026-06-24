#include <Arduino.h>
#include <WiFi.h>
#include <ESP32Servo.h>
#include <WebServer.h>

#define SterownikB 2
#define SterownikB2 3
#define SterownikA 0
#define SterownikA2 1
#define ServoPin 27

void Front();
void Back();
void Stay();
void ZmianaKatu(Servo s, int kat);

Servo myServo;

const char *ssid = "Samochodzik";
const char *password = "Samolodzik";

WebServer server(80);

void handleRoot()
{
  String html = "<!DOCTYPE html>"
                ""
                "<html lang='pl'>"
                "<head>"
                "    <meta charset='utf-8' content='user-scalable=no'/>"
                "    <title>Ketchup auto</title>"
                "    <style>"
                "        html {"
                "            background: repeating-conic-gradient(#F08080 0 25%, #0000 0 50%) 50% / 100px 100px"
                "        }"
                "    </style>"
                "</head>"
                "<body style='position: fixed; font-family: 'Comic Sans MS'; color: rgb(255,0,0); font-size: xx-large;'>"
                "    <h1 style='text-align: center'>"
                "        KETCHUP"
                "    </h1>"
                "    <h5 style='text-align: center'>"
                "        czy coś"
                "    </h5>"
                "    <p style='text-align: center;'>"
                "        X: <span id='x_coordinate'> </span>"
                "        Y: <span id='y_coordinate'> </span>"
                "        Prędkość: <span id='speed'> </span> %"
                "        Kąt: <span id='angle'> </span> °"
                "    </p>"
                "    <canvas id='canvas' name='joystick'></canvas>"
                "    <script>"
                "        function send(x, y, speed, angle) {"
                "            var data = {'x': x, 'y': y, 'speed': speed, 'angle': angle};"
                "            data = JSON.stringify(data);"
                "        }"
                "    </script>"
                "    <script>"
                "        var canvas, ctx;"
                ""
                "        window.addEventListener('load', () => {"
                ""
                "            canvas = document.getElementById('canvas');"
                "            ctx = canvas.getContext('2d');          "
                "            resize(); "
                ""
                "            document.addEventListener('mousedown', startDrawing);"
                "            document.addEventListener('mouseup', stopDrawing);"
                "            document.addEventListener('mousemove', Draw);"
                ""
                "            document.addEventListener('touchstart', startDrawing);"
                "            document.addEventListener('touchend', stopDrawing);"
                "            document.addEventListener('touchcancel', stopDrawing);"
                "            document.addEventListener('touchmove', Draw);"
                "            window.addEventListener('resize', resize);"
                ""
                "            document.getElementById('x_coordinate').innerText = 0;"
                "            document.getElementById('y_coordinate').innerText = 0;"
                "            document.getElementById('speed').innerText = 0;"
                "            document.getElementById('angle').innerText = 0;"
                "        });"
                ""
                "      "
                ""
                ""
                "        var width, height, radius, x_orig, y_orig;"
                "        function resize() {"
                "            width = window.innerWidth;"
                "            radius = 70;"
                "            height = radius * 6.5;"
                "            ctx.canvas.width = width;"
                "            ctx.canvas.height = height;"
                "            background();"
                "            joystick(width / 2, height / 3);"
                "        }"
                ""
                "        function background() {"
                "            x_orig = width / 2;"
                "            y_orig = height / 3;"
                ""
                "            ctx.beginPath();"
                "            ctx.arc(x_orig, y_orig, radius + 40, 0, Math.PI * 2, true);"
                "            ctx.fillStyle = '#ECE5E5';"
                "            ctx.fill();"
                "        }"
                ""
                "        function joystick(width, height) {"
                "            ctx.beginPath();"
                "            ctx.arc(width, height, radius, 0, Math.PI * 2, true);"
                "            ctx.fillStyle = '#FF0000';"
                "            ctx.fill();"
                "            ctx.strokeStyle = '#F6A0A0';"
                "            ctx.lineWidth = 8;"
                "            ctx.stroke();"
                "        }"
                ""
                "        let coord = { x: 0, y: 0 };"
                "        let paint = false;"
                ""
                "        function getPosition(event) {"
                "            var mouse_x = event.clientX || event.touches[0].clientX;"
                "            var mouse_y = event.clientY || event.touches[0].clientY;"
                "            coord.x = mouse_x - canvas.offsetLeft;"
                "            coord.y = mouse_y - canvas.offsetTop;"
                "        }"
                ""
                "        function is_it_in_the_circle() {"
                "            var current_radius = Math.sqrt(Math.pow(coord.x - x_orig, 2) + Math.pow(coord.y - y_orig, 2));"
                "            if (radius >= current_radius) return true"
                "            else return false"
                "        }"
                ""
                ""
                "        function startDrawing(event) {"
                "            paint = true;"
                "            getPosition(event);"
                "            if (is_it_in_the_circle()) {"
                "                ctx.clearRect(0, 0, canvas.width, canvas.height);"
                "                background();"
                "                joystick(coord.x, coord.y);"
                "                Draw();"
                "            }"
                "        }"
                ""
                ""
                "        function stopDrawing() {"
                "            paint = false;"
                "            ctx.clearRect(0, 0, canvas.width, canvas.height);"
                "            background();"
                "            joystick(width / 2, height / 3);"
                "            document.getElementById('x_coordinate').innerText = 0;"
                "            document.getElementById('y_coordinate').innerText = 0;"
                "            document.getElementById('speed').innerText = 0;"
                "            document.getElementById('angle').innerText = 0;"
                ""
                "        }"
                ""
                "        function Draw(event) {"
                ""
                "            if (paint) {"
                "                ctx.clearRect(0, 0, canvas.width, canvas.height);"
                "                background();"
                "                var angle_in_degrees,x, y, speed;"
                "                var angle = Math.atan2((coord.y - y_orig), (coord.x - x_orig));"
                ""
                "                if (Math.sign(angle) == -1) {"
                "                    angle_in_degrees = Math.round(-angle * 180 / Math.PI);"
                "                }"
                "                else {"
                "                    angle_in_degrees =Math.round( 360 - angle * 180 / Math.PI);"
                "                }"
                ""
                ""
                "                if (is_it_in_the_circle()) {"
                "                    joystick(coord.x, coord.y);"
                "                    x = coord.x;"
                "                    y = coord.y;"
                "                }"
                "                else {"
                "                    x = radius * Math.cos(angle) + x_orig;"
                "                    y = radius * Math.sin(angle) + y_orig;"
                "                    joystick(x, y);"
                "                }"
                ""
                "            "
                "                getPosition(event);"
                ""
                "                var speed =  Math.round(100 * Math.sqrt(Math.pow(x - x_orig, 2) + Math.pow(y - y_orig, 2)) / radius);"
                ""
                "                var x_relative = Math.round(x - x_orig);"
                "                var y_relative = Math.round(y - y_orig);"
                "                "
                ""
                "                document.getElementById('x_coordinate').innerText =  x_relative;"
                "                document.getElementById('y_coordinate').innerText =y_relative ;"
                "                document.getElementById('speed').innerText = speed;"
                "                document.getElementById('angle').innerText = angle_in_degrees;"
                ""
                "                send( x_relative,y_relative,speed,angle_in_degrees);"
                "            }"
                "        } "
                "    </script>"
                "</body>"
                "</html>";
  server.send(200, "text/html", html);
}

void setup()
{

  // auto sterownikA = digitalRead(SterownikA);
  pinMode(SterownikA, INPUT);

  // auto sterownikA2 = digitalRead(SterownikA2);
  pinMode(SterownikA2, INPUT);

  // auto sterownikB = digitalRead(SterownikB);
  pinMode(SterownikB, INPUT);

  // auto sterownikB2 = digitalRead(SterownikB2);
  pinMode(SterownikB2, INPUT);

  myServo.attach(ServoPin);

  ////wifi ////
  Serial.begin(115200);
  bool apStarted = WiFi.softAP(ssid, password);
  if (!apStarted)
  {
    Serial.println("[BŁĄD] Nie udało się uruchomić AP!");
    while (true)
      delay(1000);
  }

  // Serial.print(WiFi.localIP());
  Serial.print(WiFi.softAPIP());
  server.on("/", handleRoot);

  server.begin();
}

void loop()
{
  server.handleClient();
  // put your main code here, to run repeatedly:
}

void Front()
{
  digitalWrite(SterownikA, LOW);
  digitalWrite(SterownikA2, HIGH);
};

void Back()
{
  digitalWrite(SterownikA, HIGH);
  digitalWrite(SterownikA2, LOW);
};

void Stay()
{
  digitalWrite(SterownikA, LOW);
  digitalWrite(SterownikA2, LOW);
};

void ZmianaKatu(Servo s, int kat)
{
  s.write(kat);
};
