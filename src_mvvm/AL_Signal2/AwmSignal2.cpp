#include <AL_Signal2/BuildOptions.h>

#include <AL_Signal2/AwmSignal2.h>


static AwmSignal2* _Inst = NULL;

void AwmSignal2::CreateInst(QApplication* app)
{
	if (_Inst == NULL) {
		_Inst = new AwmSignal2(app);
	}
}

AwmSignal2* AwmSignal2::GetInst() { return _Inst; }


AwmSignal2::AwmSignal2(QApplication* app) : QObject(app)
{
    
}

