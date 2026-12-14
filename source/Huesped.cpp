#include "Huesped.h"
#include <cstring>

static_assert(sizeof(Huesped) == 3 * Huesped::LONGITUD_TEXTO + sizeof(unsigned int),
              "El tamaño de Huesped debe permanecer estable para los .dat");

constexpr std::size_t Huesped::LONGITUD_TEXTO;

namespace {

bool copiarTexto(char* destino, const std::string& valor) {
	if (valor.size() >= Huesped::LONGITUD_TEXTO) return false;
	std::memset(destino, 0, Huesped::LONGITUD_TEXTO);
	std::memcpy(destino, valor.data(), valor.size());
	return true;
}

} // namespace

Huesped::Huesped()
	: m_Nombre(), m_Apellido(), m_dni(0), m_CorreoElectronico() {}

Huesped::Huesped(const std::string& nombre, const std::string& apellido,
	             unsigned int dni, const std::string& correo)
	: Huesped() {
	setNombre(nombre);
	setApellido(apellido);
	m_dni = dni;
	setCorreoElectronico(correo);
}

const char* Huesped::getNombre() const { return m_Nombre; }
const char* Huesped::getApellido() const { return m_Apellido; }
unsigned int Huesped::getDni() const { return m_dni; }
const char* Huesped::getCorreoElectronico() const { return m_CorreoElectronico; }

bool Huesped::setNombre(const std::string& nombre) { return copiarTexto(m_Nombre, nombre); }
bool Huesped::setApellido(const std::string& apellido) { return copiarTexto(m_Apellido, apellido); }
bool Huesped::setDni(unsigned int dni) { m_dni = dni; return true; }

bool Huesped::setCorreoElectronico(const std::string& correo) {
	return copiarTexto(m_CorreoElectronico, correo);
}
