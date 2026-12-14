#ifndef PAGO_H
#define PAGO_H

#include "Fecha.h"
#include <string>

enum class MetodoPago {
	Efectivo,
	Tarjeta,
	Transferencia,
	Otro
};

enum class TipoPago {
	Sena,
	Saldo,
	Devolucion
};

inline std::string MetodoPagoAString(MetodoPago metodo) {
	switch (metodo) {
		case MetodoPago::Efectivo:      return "Efectivo";
		case MetodoPago::Tarjeta:       return "Tarjeta";
		case MetodoPago::Transferencia: return "Transferencia";
		default:                        return "Otro";
	}
}

inline std::string TipoPagoAString(TipoPago tipo) {
	switch (tipo) {
		case TipoPago::Sena:       return "Sena";
		case TipoPago::Saldo:      return "Saldo";
		case TipoPago::Devolucion: return "Devolucion";
	}
	return "Saldo";
}

class Pago {
private:
	unsigned int m_id;
	unsigned int m_idReserva;
	Fecha m_fecha;
	float m_monto;
	MetodoPago m_metodo;
	TipoPago m_tipo;
	std::string m_usuario;
	std::string m_observaciones;

public:
	Pago();
	Pago(unsigned int idReserva, const Fecha& fecha, float monto,
	     MetodoPago metodo, TipoPago tipo, const std::string& usuario,
	     const std::string& observaciones = "");

	unsigned int getId() const;
	unsigned int getIdReserva() const;
	const Fecha& getFecha() const;
	float getMonto() const;
	MetodoPago getMetodo() const;
	TipoPago getTipo() const;
	const std::string& getUsuario() const;
	const std::string& getObservaciones() const;

	bool setId(unsigned int id);
	bool setIdReserva(unsigned int idReserva);
	bool setFecha(const Fecha& fecha);
	bool setMonto(float monto);
	bool setMetodo(MetodoPago metodo);
	bool setTipo(TipoPago tipo);
	bool setUsuario(const std::string& usuario);
	bool setObservaciones(const std::string& observaciones);
};

#endif
