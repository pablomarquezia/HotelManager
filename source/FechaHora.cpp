#include "FechaHora.h"
#include <cstdio>
#include <ctime>

FechaHora::FechaHora()
	: m_fecha(), m_hora(0), m_minuto(0) {}

FechaHora::FechaHora(unsigned int d, unsigned int m, unsigned int a,
					 unsigned int h, unsigned int min)
	: m_fecha(d, m, a), m_hora(h), m_minuto(min) {}

const Fecha& FechaHora::getFecha() const { return m_fecha; }
unsigned int FechaHora::getHora() const { return m_hora; }
unsigned int FechaHora::getMinuto() const { return m_minuto; }

void FechaHora::setFecha(const Fecha& fecha) { m_fecha = fecha; }
void FechaHora::setHora(unsigned int hora) { m_hora = hora; }
void FechaHora::setMinuto(unsigned int minuto) { m_minuto = minuto; }

FechaHora FechaHora::DesdeFecha(const Fecha& f) {
	return FechaHora(f.getDia(), f.getMes(), f.getAnio(), 0, 0);
}

FechaHora FechaHora::Ahora() {
	std::time_t ahora = std::time(nullptr);
	std::tm* tm = std::localtime(&ahora);
	if (tm == nullptr) return DesdeFecha(Fecha());
	return FechaHora(static_cast<unsigned int>(tm->tm_mday),
					 static_cast<unsigned int>(tm->tm_mon + 1),
					 static_cast<unsigned int>(tm->tm_year + 1900),
					 static_cast<unsigned int>(tm->tm_hour),
					 static_cast<unsigned int>(tm->tm_min));
}

bool FechaHora::esValida() const {
	if (!m_fecha.esValida()) return false;
	if (m_hora > 23) return false;
	if (m_minuto > 59) return false;
	return true;
}

bool FechaHora::operator==(const FechaHora& otra) const {
	return m_fecha == otra.getFecha() && m_hora == otra.getHora() && m_minuto == otra.getMinuto();
}

bool FechaHora::operator!=(const FechaHora& otra) const {
	return !(*this == otra);
}

bool FechaHora::operator<(const FechaHora& otra) const {
	if (m_fecha != otra.getFecha()) return m_fecha < otra.getFecha();
	if (m_hora != otra.getHora()) return m_hora < otra.getHora();
	return m_minuto < otra.getMinuto();
}

bool FechaHora::operator<=(const FechaHora& otra) const {
	return (*this < otra) || (*this == otra);
}

bool FechaHora::operator>(const FechaHora& otra) const {
	return !(*this <= otra);
}

bool FechaHora::operator>=(const FechaHora& otra) const {
	return !(*this < otra);
}

FechaHora FechaHora::SumarSegundos(long segundos) const {
	// Convertir a time_t, sumar, volver a descomponer
	std::tm tm = {};
	tm.tm_mday = static_cast<int>(m_fecha.getDia());
	tm.tm_mon = static_cast<int>(m_fecha.getMes()) - 1;
	tm.tm_year = static_cast<int>(m_fecha.getAnio()) - 1900;
	tm.tm_hour = static_cast<int>(m_hora);
	tm.tm_min = static_cast<int>(m_minuto);
	tm.tm_sec = 0;
	tm.tm_isdst = -1;

	std::time_t tiempo = std::mktime(&tm);
	if (tiempo == static_cast<std::time_t>(-1)) return *this;

	tiempo += segundos;

	std::tm* resultado = std::localtime(&tiempo);
	if (resultado == nullptr) return *this;

	return FechaHora(static_cast<unsigned int>(resultado->tm_mday),
					 static_cast<unsigned int>(resultado->tm_mon + 1),
					 static_cast<unsigned int>(resultado->tm_year + 1900),
					 static_cast<unsigned int>(resultado->tm_hour),
					 static_cast<unsigned int>(resultado->tm_min));
}

FechaHora FechaHora::SumarMinutos(long minutos) const {
	return SumarSegundos(minutos * 60L);
}

FechaHora FechaHora::SumarHoras(long horas) const {
	return SumarSegundos(horas * 3600L);
}

std::string FechaHora::toString() const {
	char buffer[20];
	std::snprintf(buffer, sizeof(buffer), "%02u/%02u/%04u %02u:%02u",
				  m_fecha.getDia(), m_fecha.getMes(), m_fecha.getAnio(), m_hora, m_minuto);
	return std::string(buffer);
}

std::string FechaHora::toStringFecha() const {
	return m_fecha.toString();
}

std::string FechaHora::toStringHora() const {
	char buffer[6];
	std::snprintf(buffer, sizeof(buffer), "%02u:%02u", m_hora, m_minuto);
	return std::string(buffer);
}

bool FechaHora::esMismoDia(const FechaHora& otra) const {
	return m_fecha == otra.getFecha();
}
