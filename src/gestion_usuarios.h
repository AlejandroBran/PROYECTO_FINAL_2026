#ifndef GESTION_USUARIOS_H_
#define GESTION_USUARIOS_H_

#include <memory>
#include <string>
#include <unordered_map>

#include "mensajes.h"

// Datos de cada usuario registrado junto con su propia lista enlazada de mensajes
struct Usuario
{
  std::string id_usuario;
  std::string nombre_alias;
  int codigo_numerico;
  std::unique_ptr<Nodo> historial;
};

// Clase que administra los usuarios utilizando std::unordered_map de la STL
class TablaHashUsuarios
{
public:
  TablaHashUsuarios();
  ~TablaHashUsuarios();

  // Operaciones principales sobre los usuarios
  bool RegistrarUsuario(const std::string &id, const std::string &nombre,
                        int codigo_num);
  bool ActualizarUsuario(const std::string &id, const std::string &nuevo_alias);
  Usuario *BuscarUsuario(const std::string &id);
  bool ExisteUsuario(const std::string &id) const;
  bool EliminarUsuario(const std::string &id);

  // Asocia un mensaje entre un usuario emisor y un usuario receptor
  bool EnviarMensajeUsuario(const std::string &id_emisor,
                            const std::string &id_receptor,
                            const std::string &texto);
  void MostrarHistorialUsuario(const std::string &id);
  void ListarUsuarios() const;

private:
  // Mapa hash que asocia la clave unica (ID) con los datos del Usuario
  std::unordered_map<std::string, Usuario> tabla_;
};

#endif // GESTION_USUARIOS_H_
