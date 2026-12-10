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

struct Pago {
	unsigned int id;
	unsigned int idReserva;
	Fecha fecha;
	float monto;
	MetodoPago metodo;
	TipoPago tipo;
	std::string usuario;
	std::string observaciones;

	Pago()
		: id(0), idReserva(0), fecha(), monto(0.0f),
		  metodo(MetodoPago::Efectivo), tipo(TipoPago::Saldo) {}

	Pago(unsigned int idReserva, const Fecha& fecha, float monto,
	     MetodoPago metodo, TipoPago tipo, const std::string& usuario,
	     const std::string& observaciones = "")
		: id(0), idReserva(idReserva), fecha(fecha), monto(monto),
		  metodo(metodo), tipo(tipo), usuario(usuario),
		  observaciones(observaciones) {}
};

#endif
