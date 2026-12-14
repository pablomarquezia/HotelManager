#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "FechaHora.h"
#include <wx/timer.h>
#include <functional>

// Callback tipo: se invoca en cada tick del simulador con la nueva FechaHora
typedef std::function<void(const FechaHora&, void*)> SimuladorTickCallback;

class Simulador : public wxEvtHandler {
public:
	Simulador();
	~Simulador();

	// Iniciar/detener el simulador
	void Iniciar();
	void Detener();
	bool EstaActivo() const;

	// Velocidad: multiplicador de segundos reales por segundo simulado
	// 1 = tiempo real, 6 = 6 segundos por segundo, 60 = 1 minuto/seg, 3600 = 1 hora/seg
	void SetVelocidad(unsigned int segundosPorSegundo);
	unsigned int GetVelocidad() const;

	// Fecha y hora actual simulada
	FechaHora GetAhora() const;
	void SetAhora(const FechaHora& fh);

	// Conectar callback para notificar cada tick
	void SetTickCallback(SimuladorTickCallback cb, void* usuario);

private:
	wxTimer m_timer;
	FechaHora m_ahora;
	unsigned int m_segundosPorSegundo; // velocidad
	bool m_activo;
	SimuladorTickCallback m_callback;
	void* m_usuario;

	void OnTimer(wxTimerEvent& event);
};

#endif
