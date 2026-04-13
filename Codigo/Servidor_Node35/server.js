/**
 * ==============================================
 * Proyecto Sensor de Movimiento
 * ESP32 + Node.js + MongoDB Atlas
 * ==============================================
 */

// Carga las variables de entorno desde el archivo .env
require('dotenv').config();

const express = require('express');
const { MongoClient } = require('mongodb');

const app = express();

// Middleware para servir archivos estáticos desde la carpeta 'public' (ej. HTML, CSS, JS del frontend)
app.use(express.static('public'));

// Middleware para parsear el cuerpo de las peticiones en formato JSON
app.use(express.json());

const PORT = 3000;

// Inicializa el cliente de MongoDB usando la URI proporcionada en las variables de entorno
const client = new MongoClient(process.env.MONGO_URI);

/**
 * Establece la conexión con la base de datos MongoDB Atlas.
 * Se ejecuta al iniciar el servidor para garantizar que la BD esté lista.
 * * @async
 * @function conectarDB
 * @returns {Promise<void>}
 */
async function conectarDB() {
    try {
        await client.connect();
        console.log("✅ Conectado a MongoDB Atlas correctamente");
    } catch (error) {
        console.error("❌ Error al conectar a MongoDB:", error);
    }
}

conectarDB();

/**
 * Ruta GET: Obtener historial de movimientos
 * Extrae todos los registros de la colección "movimientos" y los devuelve
 * ordenados por fecha de manera descendente (los más recientes primero).
 * * @route GET /api/movimientos
 * @returns {Array} JSON con la lista de movimientos registrados.
 */
app.get("/api/movimientos", async (req, res) => {
    // Selecciona la base de datos y la colección
    const db = client.db("sensorDB");
    const collection = db.collection("movimientos");

    // Realiza la búsqueda y ordena (fecha: -1 indica orden descendente)
    const datos = await collection.find().sort({fecha:-1}).toArray();

    res.json(datos);
});

/**
 * Ruta POST: Registrar un nuevo movimiento
 * Recibe los datos enviados por el ESP32, los valida y los inserta en la base de datos.
 * * @route POST /api/movimiento
 * @param {string} req.body.sensorId - Identificador único del sensor.
 * @param {number} req.body.movimiento - Estado del movimiento (1 para detectado, 0 para no detectado).
 * @param {string} req.body.ubicacion - Lugar físico donde está el sensor.
 * @returns {Object} JSON con el mensaje de éxito y el ID del registro, o un mensaje de error.
 */
app.post("/api/movimiento", async (req, res) => {
    try {
        // Desestructuración de los datos recibidos en el cuerpo de la petición
        const { sensorId, movimiento, ubicacion } = req.body;

        // ===== VALIDACIONES =====
        
        // Verifica que todos los campos requeridos existan en el payload
        if (!sensorId || movimiento === undefined || !ubicacion) {
            return res.status(400).json({ error: "Todos los campos son obligatorios" });
        }

        // Verifica que el valor del movimiento sea estrictamente un estado binario válido (0 o 1)
        if (movimiento !== 0 && movimiento !== 1) {
            return res.status(400).json({ error: "Movimiento debe ser 0 o 1" });
        }
        // =======================

        const db = client.db("sensorDB");
        const collection = db.collection("movimientos");

        // Construcción del objeto que se insertará en la BD
        const nuevoRegistro = {
            sensorId: sensorId.trim(),           // Elimina espacios en blanco al inicio y final
            movimiento: Number(movimiento),      // Asegura que el valor se guarde como tipo Number
            ubicacion: ubicacion.trim(),         // Elimina espacios en blanco al inicio y final
            fecha: new Date()                    // Agrega la marca de tiempo (timestamp) actual del servidor
        };

        // Inserción del documento en MongoDB
        const resultado = await collection.insertOne(nuevoRegistro);

        // Respuesta exitosa al ESP32
        res.status(201).json({
            mensaje: "Movimiento guardado correctamente",
            id: resultado.insertedId
        });

    } catch (error) {
        // Captura de errores inesperados (ej. pérdida de conexión con la BD)
        console.error("Error interno:", error);
        res.status(500).json({ error: "Error interno del servidor" });
    }
});

/**
 * Iniciar servidor
 * Levanta la aplicación Express en el puerto definido.
 */
app.listen(PORT, () => {
    console.log(`🚀 Servidor corriendo en http://localhost:${PORT}`);
});