#include <wx/image.h>
#include "Application.h"
#include "WinHotel.h"

IMPLEMENT_APP(Application)

bool Application::OnInit() {
	wxInitAllImageHandlers();

	WinHotel::DialogLogin dlg(NULL, m_sesion);
	if (dlg.ShowModal() != wxID_OK || !dlg.loginExitoso()) {
		return false;
	}

	if (!m_sesion.estaIniciada()) {
		return false;
	}

	WinHotel* win = new WinHotel(NULL, m_sesion);
	win->Show();
	SetTopWindow(win);
	return true;
}
