#include "gestion_usuarios.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

// Constructor por defecto
TablaHashUsuarios::TablaHashUsuarios() = default;

// Libera iterativamente la lista enlazada de mensajes de cada usuario al cerrar
TablaHashUsuarios::~TablaHashUsuarios()
{
  for (auto &par : tabla_)
  {
    LimpiarLista(par.second.historial);
  }
  tabla_.clear();
}

// Guarda un nuevo usuario en el unordered_map si su ID no esta repetido
bool TablaHashUsuarios::RegistrarUsuario(const std::string &id,
                                         const std::string &nombre,
                                         int codigo_num)
{
  if (id.empty() || ExisteUsuario(id))
  {
    return false;
  }

  Usuario nuevo_usuario;
  nuevo_usuario.id_usuario = id;
  nuevo_usuario.nombre_alias = nombre;
  nuevo_usuario.codigo_numerico = codigo_num;
  nuevo_usuario.historial = nullptr;

  // Inserta el par clave-valor moviendo el unique_ptr del historial
  tabla_.emplace(id, std::move(nuevo_usuario));
  return true;
}

// Cambia el alias de un usuario existente
bool TablaHashUsuarios::ActualizarUsuario(const std::string &id,
                                          const std::string &nuevo_alias)
{
  if (id.empty() || nuevo_alias.empty())
  {
    return false;
  }

  Usuario *usr = BuscarUsuario(id);
  if (usr == nullptr)
  {
    return false;
  }

  usr->nombre_alias = nuevo_alias;
  return true;
}

// Busca un usuario en tiempo constante promedio O(1) usando find()
Usuario *TablaHashUsuarios::BuscarUsuario(const std::string &id)
{
  if (id.empty())
    return nullptr;

  auto it = tabla_.find(id);
  if (it != tabla_.end())
  {
    return &(it->second);
  }
  return nullptr;
}

// Comprueba si un ID existe en el mapa usando count()
bool TablaHashUsuarios::ExisteUsuario(const std::string &id) const
{
  if (id.empty())
    return false;
  return tabla_.count(id) > 0;
}

// Borra un usuario y limpia su historial de mensajes usando erase()
bool TablaHashUsuarios::EliminarUsuario(const std::string &id)
{
  if (id.empty())
    return false;

  auto it = tabla_.find(id);
  if (it == tabla_.end())
  {
    return false;
  }

  LimpiarLista(it->second.historial);
  tabla_.erase(it);
  return true;
}

// Asocia el mensaje en la conversacion del usuario emisor y lo almacena en su lista enlazada el receptor
bool TablaHashUsuarios::EnviarMensajeUsuario(const std::string &id_emisor,
                                             const std::string &id_receptor,
                                             const std::string &texto)
{
  Usuario *emisor = BuscarUsuario(id_emisor);
  Usuario *receptor = BuscarUsuario(id_receptor);

  if (emisor == nullptr || receptor == nullptr)
  {
    return false;
  }

  // Guarda el mensaje en el historial del emisor
  auto msg_emisor = CrearMensaje(emisor->codigo_numerico, emisor->nombre_alias,
                                 receptor->codigo_numerico,
                                 receptor->nombre_alias, texto);
  AlmacenarEnLista(emisor->historial, std::move(msg_emisor));

  // Si emisor y receptor son diferentes, guarda el mensaje en el historial del receptor
  if (id_emisor != id_receptor)
  {
    auto msg_receptor = CrearMensaje(emisor->codigo_numerico, emisor->nombre_alias,
                                     receptor->codigo_numerico,
                                     receptor->nombre_alias, texto);
    AlmacenarEnLista(receptor->historial, std::move(msg_receptor));
  }
  return true;
}

// Muestra todos los mensajes enviados por un usuario especifico
void TablaHashUsuarios::MostrarHistorialUsuario(const std::string &id)
{
  Usuario *usr = BuscarUsuario(id);
  if (usr == nullptr)
  {
    std::cout << "\n[!] Usuario \"" << id << "\" no encontrado en el sistema.\n";
    return;
  }

  std::cout << "\n=============================================\n";
  std::cout << " HISTORIAL DE MENSAJES DE: " << usr->nombre_alias
            << " (ID: " << usr->id_usuario << ")\n";
  std::cout << "=============================================\n";
  RecorrerLista(usr->historial.get());
}

// Recorre el unordered_map mostrando los datos y la cubeta asignada por la STL
void TablaHashUsuarios::ListarUsuarios() const
{
  std::cout << "\n=============================================\n";
  std::cout << "       LISTA DE USUARIOS REGISTRADOS         \n";
  std::cout << "=============================================\n";

  if (tabla_.empty())
  {
    std::cout << "   (No hay usuarios registrados en la tabla hash)\n";
    return;
  }

  for (const auto &par : tabla_)
  {
    std::size_t cubeta = tabla_.bucket(par.first);
    std::cout << " - Cubeta [" << cubeta << "] -> ID: " << par.second.id_usuario
              << " | Alias: " << par.second.nombre_alias
              << " | Codigo: " << par.second.codigo_numerico << "\n";
  }
}
