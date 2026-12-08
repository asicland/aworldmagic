#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/Project/NewProjectDlg.h>

namespace AL_ViewModel
{
	namespace Project
	{

		NewProjectDlg::NewProjectDlg(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
			: BaseDlg(modelMain, parent)
		{

			

		}

		const QAbstractItemModel* NewProjectDlg::GetModelData()
		{
			return nullptr;
		}

		void NewProjectDlg::SetupSignal(QObject* qmlObject)
		{
			// Changed: 25.08.2026 — Connect createProject including socName.
			connect(qmlObject, SIGNAL(createProject(QString, QString, QString, QString, QString, int)),
				this, SLOT(slotCreateProject(QString, QString, QString, QString, QString, int)));
		}

		//-----------------------------------------------------------------------------
		// Function: NewProjectDlg::slotCreateProject()
		// Changed: 25.08.2026 — Forward socName on signalProjectCreateRun for V1 rename.
		//-----------------------------------------------------------------------------
		void NewProjectDlg::slotCreateProject(QString projectName, QString socName, QString vendor, QString version, QString cpuType, int projectVersion)
		{
			EProjectVersionType eProjectVersionType;

			eProjectVersionType = projectVersion == 1 ? EProjectVersionType::Ver_1 : EProjectVersionType::Ver_0;

			emit AwmSignal2::GetInst()->signalProjectCreateRun(
				projectName,
				vendor,
				version,
				AwmConst::Inst()->GetECpuTypeFromString(cpuType),
				eProjectVersionType,
				socName,
				QString());
		}
	}

}; // end of 'namespace AL_ViewModels'
