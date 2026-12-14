#ifndef APPLICATION_H
#define APPLICATION_H

#include <wx/app.h>
#include "Sesion.h"

class Application : public wxApp {
public:
	virtual bool OnInit();

private:
	Sesion m_sesion;
};

#endif
