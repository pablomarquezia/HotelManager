#ifndef FECHAHORA_H
#define FECHAHORA_H

#include "Fecha.h"

class FechaHora {
private:
	Fecha m_fecha;
	unsigned int m_hora;   // 0-23
	unsigned int m_minuto; // 0-59

public:
	FechaHora();
	FechaHora(unsigned int d, unsigned int m, unsigned int a,
			  unsigned int h, unsigned int min);

	const Fecha& getFecha() const;
	unsigned int getHora() const;
	unsigned int getMinuto() const;

	void setFecha(const Fecha& fecha);
	void setHora(unsigned int hora);
	void setMinuto(unsigned int minuto);

	static FechaHora DesdeFecha(const Fecha& f);
	static FechaHora Ahora();

	bool esValida() const;
	bool operator==(const FechaHora& otra) const;
	bool operator!=(const FechaHora& otra) const;
	bool operator<(const FechaHora& otra) const;
	bool operator<=(const FechaHora& otra) const;
	bool operator>(const FechaHora& otra) const;
	bool operator>=(const FechaHora& otra) const;

	// Suma segundos (puede cruzar días)
	FechaHora SumarSegundos(long segundos) const;
	// Suma minutos
	FechaHora SumarMinutos(long minutos) const;
	// Suma horas
	FechaHora SumarHoras(long horas) const;

	std::string toString() const;          // dd/mm/aaaa HH:MM
	std::string toStringFecha() const;     // dd/mm/aaaa
	std::string toStringHora() const;      // HH:MM

	bool esMismoDia(const FechaHora& otra) const;
};

#endif
