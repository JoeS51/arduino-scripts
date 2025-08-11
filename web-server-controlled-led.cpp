#include <WiFiS3.h>

const char ssid[] = "NETGEAR52";
const char pass[] = "calmbird732";

WiFiServer server(80);

const int LED_PIN = 7;

void sendHTML(WiFiClient &client, const String &body)
{
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html; charset=utf-8");
    client.println("Connection: close");
    client.println();
    client.print(body);
}

void sendJSON(WiFiClient &client, const String &json, int status = 200)
{
    client.print("HTTP/1.1 ");
    client.print(status);
    client.println(" OK");
    client.println("Content-Type: application/json; charset=utf-8");
    client.println("Access-Control-Allow-Origin: *"); // optional CORS
    client.println("Connection: close");
    client.println();
    client.print(json);
}

void setup()
{
    Serial.begin(9600);
    delay(4000);

    Serial.print("Connecting to ");
    Serial.println(ssid);
    int tries = 0;
    int status = WiFi.begin(ssid, pass);
    while (tries < 20)
    {
        Serial.print(".");
        Serial.println(tries);
        delay(1000);
        status = WiFi.status();
        tries++;
    }
    Serial.println("Connected bros");
    Serial.println(WiFi.localIP());
    server.begin();
    pinMode(8, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(8, HIGH);
}

void loop()
{
    WiFiClient client = server.available();
    if (!client)
        return;

    unsigned long start = millis();
    while (!client.available() && millis() - start < 2000)
    {
        delay(1);
    }
    if (!client.available())
    {
        client.stop();
        return;
    }

    String reqLine = client.readStringUntil('\r');
    client.readStringUntil('\n');
    reqLine.trim();

    while (client.connected())
    {
        String h = client.readStringUntil('\r');
        client.readStringUntil('\n');
        if (h == "\0" || h == "")
            break;
    }

    String method, fullpath;
    int sp1 = reqLine.indexOf(' ');
    int sp2 = reqLine.indexOf(' ', sp1 + 1);
    if (sp1 != -1 && sp2 != -1)
    {
        method = reqLine.substring(0, sp1);
        fullpath = reqLine.substring(sp1 + 1, sp2);
    }
    else
    {
        sendHTML(client, "<h1>400 Bad Request</h1>");
        client.stop();
        return;
    }

    String path = fullpath;
    String query = "";
    int qpos = fullpath.indexOf('?');
    if (qpos != -1)
    {
        path = fullpath.substring(0, qpos);
        query = fullpath.substring(qpos + 1);
    }

    // ROUTES
    if (path == "/")
    {
        String page =
            "<!doctype html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width'>"
            "<title>Arduino LED</title></head><body style='font-family:system-ui'>"
            "<h1>LED Control</h1>"
            "<p>Built-in LED pin: " +
            String(LED_PIN) + "</p>"
                              "<p><a href='/led/on'><button>ON</button></a> "
                              "<a href='/led/off'><button>OFF</button></a></p>"
                              "<hr><h3>API</h3>"
                              "<code>/api/led?pin=13&state=1</code> (state: 0 or 1)"
                              "</body></html>";
        sendHTML(client, page);
    }
    else if (path == "/led/on")
    {
        digitalWrite(LED_PIN, LOW);
        sendHTML(client, "<h1>LED ON</h1><p><a href=\"/\">Back</a></p>");
    }
    else if (path == "/led/off")
    {
        digitalWrite(LED_PIN, HIGH);
        sendHTML(client, "<h1>LED OFF</h1><p><a href=\"/\">Back</a></p>");
    }
    else
    {
        sendHTML(client, "<h1>404 Not Found</h1>");
    }

    delay(1);
    client.stop();
}