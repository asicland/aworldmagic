#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerShell.h>



namespace AL_ViewModel
{
	namespace TextArea
	{
		DesignerShell::DesignerShell(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
			: Base(modelMain, parent)
			, _QmlObject(nullptr)
			, _CommandManager(QSharedPointer<DesignerCommand::Manager>(new DesignerCommand::Manager(modelMain))
			)
		{

		}

		const QAbstractItemModel* DesignerShell::GetModelData()
		{
			return nullptr;
		}

		void DesignerShell::SetupSignal(QObject* qmlObject)
		{
			_QmlObject = qmlObject;
			connect(qmlObject, SIGNAL(commandEntered(QString)), this, SLOT(slotCommandEntered(QString)));
		}

		void DesignerShell::slotCommandEntered(QString command)
		{
			QSharedPointer<DesignerCommand::ResponseR> responseR = _CommandManager->Execute(command);

			//qInfo() << "[DesignerShell::slotCommandEntered] ret=" << resString;
			if (responseR->GetValue() == TCL_OK) {
				QMetaObject::invokeMethod(this->_QmlObject, "appendResponse", Q_ARG(QVariant, responseR->GetMsg()));
			}
			else  {
				QMetaObject::invokeMethod(this->_QmlObject, "appendError", Q_ARG(QVariant, responseR->GetMsg()));
			}
		}

	/*
		int DesignerShell::ccTCL_debugTcl(Tcl_Interp* inter_tcl, int argc, const char* argv[])
		{
			QString resultText = QString::asprintf("[ SYSTEM ] | Debug TCL | TCL Interpreter is Avaliable. argc=%d ", argc);
			QMetaObject::invokeMethod(this->_QmlObject, "appendResponse", Q_ARG(QVariant, resultText));
			return TCL_OK;
		}
*/
		


	} // end of 'namespace TextArea'

}; // end of 'namespace AL_ViewModel'


