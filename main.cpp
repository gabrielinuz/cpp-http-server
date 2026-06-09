/**
 * @file main.cpp
 * @brief Demostracion de una API REST CRUD completa con subida de archivos binarios.
 */

#include "include/http_server.hpp"
#include <fstream>
#include <iostream>

int main() 
{
    try 
    {
        HttpServer server(3333);

        // Archivos UI
        server.serve_static("/", "public/index.html", "text/html");
        server.serve_static("/style.css", "public/style.css", "text/css");
        server.serve_static("/script.js", "public/script.js", "application/javascript");

        /// ==========================================
        /// DEMOSTRACIÓN DE VERBOS HTTP (CRUD)
        /// ==========================================

        /// Endpoint Dinámico: Saludo con decodificación. Consumo directo y limpio de los parámetros parseados
        server.get("/api/saludar", [](const HttpRequest& req) 
        {
            // Solicitamos la clave al DTO. Si no existe, devuelve una cadena vacía.
            std::string nombre = req.get_query_param("nombre");
            
            if (nombre.empty()) 
            {
                nombre = "Invitado Anónimo";
            }

            HttpResponse res;
            return res.set_status(HttpStatusCode::OK)
                      .set_body("Servidor C++ dice: ¡Hola, " + nombre + "!", "text/plain");
        });

        /// GET: Operacion de Lectura
        server.get("/api/recurso", [](const HttpRequest&) 
        {
            return HttpResponse().set_status(HttpStatusCode::OK)
                                 .set_body("{ 'status': 'Lectura exitosa (GET)' }", "application/json");
        });

        /// POST: Operacion de Creacion / Subida de Archivos
        server.post("/api/upload", [](const HttpRequest& req) 
        {
            std::string filename = req.get_query_param("archivo");
            if (filename.empty()) filename = "upload_anonimo.bin";

            if (req.body.empty()) 
            {
                return HttpResponse().set_status(HttpStatusCode::BadRequest)
                                     .set_body("Error: El cuerpo del archivo esta vacio.", "text/plain");
            }

            /// Escritura binaria segura RAII en disco
            std::ofstream output_file(filename, std::ios::out | std::ios::binary);
            if (!output_file) 
            {
                return HttpResponse().set_status(HttpStatusCode::InternalServerError)
                                     .set_body("Error interno escribiendo en disco.", "text/plain");
            }

            output_file.write(req.body.data(), req.body.size());
            
            return HttpResponse().set_status(HttpStatusCode::Created)
                                 .set_body("Archivo '" + filename + "' subido y guardado correctamente. Tamano: " + std::to_string(req.body.size()) + " bytes.", "text/plain");
        });

        /// PUT: Operacion de Actualizacion Completa
        server.put("/api/recurso", [](const HttpRequest&) 
        {
            return HttpResponse().set_status(HttpStatusCode::OK)
                                 .set_body("Recurso modificado por completo (PUT).", "text/plain");
        });

        /// PATCH: Operacion de Actualizacion Parcial
        server.patch("/api/recurso", [](const HttpRequest&) 
        {
            return HttpResponse().set_status(HttpStatusCode::OK)
                                 .set_body("Propiedad modificada parcialmente (PATCH).", "text/plain");
        });

        /// DELETE: Operacion de Borrado
        server.del("/api/recurso", [](const HttpRequest&) 
        {
            // El codigo 204 indica exito pero no retorna cuerpo (No Content)
            return HttpResponse().set_status(HttpStatusCode::NoContent);
        });

        server.listen_and_serve();

    } 
    catch (const std::exception& e) 
    {
        std::cerr << "Fallo critico: " << e.what() << "\n";
        return 1;
    }
    return 0;
}