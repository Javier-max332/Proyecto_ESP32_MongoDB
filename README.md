# Proyecto IoT: Sensor de Movimiento con ESP32 y MongoDB

**Estudiante:** Javier  
**Materia:** Base de Datos II y Laboratorio  
**Campus:** UAZ Jalpa  

## Descripción
Sistema de detección de movimiento utilizando un ESP32 que envía datos vía HTTP POST a un servidor Node.js, almacenando los registros en MongoDB Atlas.

## Estructura
- /Codigo: Incluye el firmware del ESP32 y el backend en Node.js.
- /Capturas: Evidencias del funcionamiento del sistema.
- data.json: Muestra de 5 registros almacenados.

## Cómo ejecutar
1. Configurar el archivo `.env` con la cadena de conexión de MongoDB.
2. Ejecutar `npm install` en la carpeta del servidor.
3. Iniciar el servidor con `node server.js`.
4. Cargar el código al ESP32 asegurando que la IP en `serverUrl` sea la correcta.