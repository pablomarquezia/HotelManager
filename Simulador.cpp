#include "Simulador.h"
#include <wx/event.h>

// ID único para el timer del simulador
static const int SIMULADOR_TIMER_ID = 99001;

Simulador::Simulador()
	: m_timer(this, SIMULADOR_TIMER_ID),
	  m_ahora(FechaHora::Ahora()),
	  m_segundosPorSegundo(1),
	  m_activo(false),
	  m_callback(nullptr),
	  m_usuario(nullptr) {
	// Conectar el evento del timer a nuestro handler
	Bind(wxEVT_TIMER, &Simulador::OnTimer, this, SIMULADOR_TIMER_ID);
}

Simulador::~Simulador() {
	Detener();
}

void Simulador::Iniciar() {
	if (m_activo) return;
	m_activo = true;
	m_timer.Start(1000); // tick cada 1 segundo real
}

void Simulador::Detener() {
	if (!m_activo) return;
	m_activo = false;
	m_timer.Stop();
}

bool Simulador::EstaActivo() const {
	return m_activo;
}

void Simulador::SetVelocidad(unsigned int segundosPorSegundo) {
	if (segundosPorSegundo == 0) segundosPorSegundo = 1;
	m_segundosPorSegundo = segundosPorSegundo;
}

unsigned int Simulador::GetVelocidad() const {
	return m_segundosPorSegundo;
}

FechaHora Simulador::GetAhora() const {
	return m_ahora;
}

void Simulador::SetAhora(const FechaHora& fh) {
	m_ahora = fh;
}

void Simulador::SetTickCallback(SimuladorTickCallback cb, void* usuario) {
	m_callback = cb;
	m_usuario = usuario;
}

void Simulador::OnTimer(wxTimerEvent& event) {
	// Avanzar el tiempo simulado por la velocidad configurada
	m_ahora = m_ahora.SumarSegundos(static_cast<long>(m_segundosPorSegundo));

	if (m_callback) {
		m_callback(m_ahora, m_usuario);
	}
}
