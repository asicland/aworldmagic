#include <AL_Comm/BuildOptions.h>

#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/AwmSignal.h>

#include <QTimer>

#include "AwmConsole_Win.hpp"
#if (AWM_OS == AWM_OS_LINUX)
#include "AwmConsole_LinuxStdio.h"
#endif

static AwmConsole* _Inst = NULL;

void AwmConsole::CreateInst()
{
#if (AWM_OS==AWM_OS_WIN)
	_Inst = new AwmConsole_Win();
#elif (AWM_OS==AWM_OS_LINUX)
	_Inst = new AwmConsole_LinuxStdio();
#else
#error "ERROR: Select OS"
#endif
}

AwmConsole* AwmConsole::GetInst() { return _Inst; }

AwmConsole::AwmConsole()
{

}

void AwmConsole::NotifyVisibilityChanged(bool visible, bool forceEmit)
{
	if (!forceEmit && _LastNotifiedVisible == visible) {
		return;
	}

	_LastNotifiedVisible = visible;

	AwmSignal* signal = AwmSignal::GetInst();
	if (!signal) {
		return;
	}

	// Queue so menu updates are not delivered while console mutexes are held.
	QTimer::singleShot(0, signal, [signal, visible]() {
		emit signal->signalMenuRequestChecked(EMainMenu::View_Show_Console, visible, 0);
	});
}


