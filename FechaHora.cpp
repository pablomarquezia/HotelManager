#include "FechaHora.h"
#include <cstdio>
#include <ctime>

FechaHora::FechaHora()
	: fecha(), hora(0), minuto(0) {}

FechaHora::FechaHora(unsigned int d, unsigned int m, unsigned int a,
					 unsigned int h, unsigned int min)
	: fecha(d, m, a), hora(h), minuto(min) {}

FechaHora FechaHora::DesdeFecha(const Fecha& f) {
	return FechaHora(f.dia, f.mes, f.anio, 0, 0);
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
	if (!fecha.esValida()) return false;
	if (hora > 23) return false;
	if (minuto > 59) return false;
	return true;
}

bool FechaHora::operator==(const FechaHora& otra) const {
	return fecha == otra.fecha && hora == otra.hora && minuto == otra.minuto;
}

bool FechaHora::operator!=(const FechaHora& otra) const {
	return !(*this == otra);
}

bool FechaHora::operator<(const FechaHora& otra) const {
	if (fecha != otra.fecha) return fecha < otra.fecha;
	if (hora != otra.hora) return hora < otra.hora;
	return minuto < otra.minuto;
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
	tm.tm_mday = static_cast<int>(fecha.dia);
	tm.tm_mon = static_cast<int>(fecha.mes) - 1;
	tm.tm_year = static_cast<int>(fecha.anio) - 1900;
	tm.tm_hour = static_cast<int>(hora);
	tm.tm_min = static_cast<int>(minuto);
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
				  fecha.dia, fecha.mes, fecha.anio, hora, minuto);
	return std::string(buffer);
}

std::string FechaHora::toStringFecha() const {
	return fecha.toString();
}

std::string FechaHora::toStringHora() const {
	char buffer[6];
	std::snprintf(buffer, sizeof(buffer), "%02u:%02u", hora, minuto);
	return std::string(buffer);
}

bool FechaHora::esMismoDia(const FechaHora& otra) const {
	return fecha == otra.fecha;
}
