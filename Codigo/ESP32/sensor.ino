/* * Proyecto: Detector de Movimiento con ESP32 y API REST  
 * Descripción: Detecta movimiento mediante un sensor PIR y envía los datos  
 * a un servidor mediante una petición HTTP POST en formato JSON.  
 */  

#include <WiFi.h>       // Librería para gestionar la conexión WiFi  
#include <HTTPClient.h> // Librería para realizar peticiones HTTP (GET, POST, etc.)  

// --- Configuración de Red --- 
const char* ssid = "rilabsoft";      // Nombre de tu red WiFi 
const char* password = "campusjalpa";    // Contraseña de tu red WiFi   

// --- Configuración del Servidor ---  
// Dirección IP y puerto donde corre tu API (Node.js, Python, etc.) 
const char* serverUrl = "http://10.10.1.199:3000/api/movimiento";   

// --- Configuración de Hardware ---  
int pirPin = 27; // Pin GPIO donde está conectado el OUT del sensor PIR  

void setup() {  
  // Inicializa la comunicación serial a 115200 baudios para ver mensajes en el monitor  
  Serial.begin(115200);  
  
  // Configura el pin del sensor PIR como entrada de datos   
  pinMode(pirPin, INPUT);  

  // Inicia el proceso de conexión al WiFi  
  WiFi.begin(ssid, password);  
  Serial.print("Conectando WiFi");  

  // Bucle de espera: no avanza hasta que la conexión sea exitosa   
  while (WiFi.status() != WL_CONNECTED) {     
    delay(500);  
    Serial.print(".");  
  }  

  // Confirmación de conexión exitosa  
  Serial.println("\nConectado!");  
}  

void loop() {  
  // Lee el estado del sensor PIR (HIGH si detecta calor/movimiento, LOW si no)   
  int movimiento = digitalRead(pirPin);  

  // --- Lógica de detección ---   
  if (movimiento == HIGH) {  
    Serial.println("Movimiento detectado");  

    // Verifica que el WiFi siga conectado antes de intentar enviar datos     
    if (WiFi.status() == WL_CONNECTED) {  
      HTTPClient http;  

      // Configura la URL de destino       
      http.begin(serverUrl);  

      // Define que el contenido que vamos a enviar es un objeto JSON       
      http.addHeader("Content-Type", "application/json");   
      
      // Construye la cadena JSON manualmente con los datos del sensor  
      // Nota: Las comillas internas se escapan con barra invertida (\")  
      String json = "{\"sensorId\":\"ESP32_01\",\"movimiento\":1,\"ubicacion\":\"Sala\"}";   
      
      // Realiza la petición POST enviando el JSON y captura el código de respuesta     
      int httpResponseCode = http.POST(json);  

      // Imprime el resultado del servidor (Ej: 200 si fue exitoso, 404 si no encontró la ruta)  
      Serial.print("Codigo de respuesta HTTP: ");  
      Serial.println(httpResponseCode);  

      // Finaliza la conexión HTTP para liberar recursos       
      http.end();  
    } else {  
      Serial.println("Error: WiFi desconectado.");  
    }  

    // Pausa de 5 segundos tras detectar movimiento para evitar saturar el servidor  
    // y dar tiempo al sensor PIR para estabilizarse.     
    delay(5000);  
  }  

  // Si no hay movimiento (movimiento == LOW), el loop vuelve a empezar    
  // instantáneamente sin hacer nada.  
}
