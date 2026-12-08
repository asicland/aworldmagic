#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/Log.h>
#include <AL_Behavior/IPXact/ProjectDesign/ViewFileList.h>

#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

namespace
{
    int FirstErrorLineInLog(const QString& pathFileName)
    {
        QFile localLogFile(pathFileName);
        if (!localLogFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return 1;
        }

        QTextStream in(&localLogFile);
        int lineNo = 0;
        while (!in.atEnd()) {
            lineNo++;
            const QString line = in.readLine();
            if (line.contains(QStringLiteral("error:"), Qt::CaseInsensitive)) {
                return lineNo;
            }
        }
        return 1;
    }

    QString BuildTcLogPathFileName(const QString& tcName)
    {
        AwmProperties* props = AwmProperties::Inst();
        if (props == nullptr) {
            return QString();
        }

        return QDir::cleanPath(
            props->Project_Default_awm()->simulation_output()
            + QStringLiteral("/")
            + tcName
            + QStringLiteral("/awm_tc.log"));
    }

	bool TC_Build_Is_Match(const QString& message, const QRegularExpression& expression, QString& tcName) {

		bool bret;
		
		const QRegularExpressionMatch failMatch = expression.match(message);
		bret = failMatch.hasMatch();
		if (bret) {
			tcName = failMatch.captured(1);
		}
		return bret;
	}

	bool TC_Build_Is_Fail_Match(const QString& message, QString& tcName) {

		static const QRegularExpression buildFailedRe(
			QStringLiteral(R"(^\[(.+)\] Build failed: (\d+) error\(s\)\.$)"));

		return TC_Build_Is_Match(message, buildFailedRe, tcName);
	}

	bool TC_Build_Is_Success_Match(const QString& message, QString& tcName) {

		static const QRegularExpression buildSucceededRe(
			QStringLiteral(R"(^\[(.+)\] Build succeeded\.$)"));

		return TC_Build_Is_Match(message, buildSucceededRe, tcName);
	}

	bool TC_Regression_Is_Success_Match(const QString& message, QString& tcName) {

		static const QRegularExpression buildSucceededRe(
			QStringLiteral(R"(^\[(.+)\] Regression succeeded\.$)"));

		return TC_Build_Is_Match(message, buildSucceededRe, tcName);
	}

	bool TC_Regression_Is_Fail_Match(const QString& message, QString& tcName) {

		static const QRegularExpression buildSucceededRe(
			QStringLiteral(R"(^\[(.+)\] Regression failed\.$)"));

		return TC_Build_Is_Match(message, buildSucceededRe, tcName);
	}

	// Parses PortMapValidator / AbstractionTypeValidator Log*Error suffix:
	// "<description>  comp=[...] busIF=[busName,absDefVlnv,logicalPort]"
	// Added: 05.06.2026 — Match any validator error message with unified comp/busIF context.
	// Changed: 10.09.2026 — Allow comp=[unknown] / invalid VLNV when busIF fields are present
	// so AbstractionType logs can still open Port Map on an already-open editor.
	bool PortMap_ValidatorLog_Is_Match(
		const QString& message,
		VLNV& componentVlnv,
		QString& busInterfaceName,
		QString& abstractionVlnv,
		QString& logicalPortName)
	{
		static const QRegularExpression portMapValidatorLogRe(
			QStringLiteral(
				R"(.+  comp=\[(.+)\] busIF=\[(.+),(.+),(.+)\])"));

		const QRegularExpressionMatch match = portMapValidatorLogRe.match(message);
		if (!match.hasMatch()) {
			return false;
		}

		const QString compText = match.captured(1).trimmed();
		busInterfaceName = match.captured(2).trimmed();
		abstractionVlnv = match.captured(3).trimmed();
		logicalPortName = match.captured(4).trimmed();

		if (busInterfaceName.isEmpty()) {
			return false;
		}

		componentVlnv = VLNV();
		// Changed: 10.09.2026 — Skip "unknown" placeholder; keep invalid VLNV for open-tab fallback.
		if (!compText.isEmpty()
			&& compText.compare(QStringLiteral("unknown"), Qt::CaseInsensitive) != 0) {
			componentVlnv = VLNV(VLNV::COMPONENT, compText, QStringLiteral(":"));
		}
		return true;
	}

	void OpenGlobalLibraryComponentBusInterfacePortMapFromLog(
		const VLNV& componentVlnv,
		const QString& busInterfaceName,
		const QString& abstractionVlnv,
		const QString& logicalPortName)
	{
		emit AwmSignal2::GetInst()->signalGlobalLibraryRequestNavigateComponentBusInterfacePortMap(
			componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
	}

	void OpenProjectLibraryComponentBusInterfacePortMapFromLog(
		const VLNV& componentVlnv,
		const QString& busInterfaceName,
		const QString& abstractionVlnv,
		const QString& logicalPortName)
	{
		emit AwmSignal2::GetInst()->signalProjectLibraryRequestNavigateComponentBusInterfacePortMap(
			componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
	}

	//-----
	// Function: OpenProjectDesignComponentBusInterfacePortMapFromLog()
	// Date: 04.11.2026
	// Opens the Project Design component port-map page from a validator log line.
	//-----
	void OpenProjectDesignComponentBusInterfacePortMapFromLog(
		const VLNV& componentVlnv,
		const QString& busInterfaceName,
		const QString& abstractionVlnv,
		const QString& logicalPortName)
	{
		emit AwmSignal2::GetInst()->signalProjectDesignRequestNavigateComponentBusInterfacePortMap(
			componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
	}

	// Parses AbstractionDefinitionValidator LogAbstractionDefinitionError suffix:
	// "<description>  absDef=[absDefVlnv,busDefVlnv,logicalPort]"
	// Changed: 20.08.2026 — Allow empty logicalPort so absDef=[vlnv,vlnv,] still matches.
	// Added: 05.06.2026
	bool AbstractionDefinition_ValidatorLog_Is_Match(
		const QString& message,
		VLNV& absDefVlnv,
		VLNV& busDefVlnv,
		QString& logicalPortName)
	{
		static const QRegularExpression abstractionDefValidatorLogRe(
			QStringLiteral(
				R"(.+  absDef=\[(.+),(.+),(.*)\])"));

		const QRegularExpressionMatch match = abstractionDefValidatorLogRe.match(message);
		if (!match.hasMatch()) {
			return false;
		}

		absDefVlnv = VLNV(VLNV::ABSTRACTIONDEFINITION, match.captured(1), QStringLiteral(":"));
		busDefVlnv = VLNV(VLNV::BUSDEFINITION, match.captured(2), QStringLiteral(":"));
		logicalPortName = match.captured(3);
		return absDefVlnv.isValid();
	}

	void OpenGlobalLibraryBusDefinitionAbstractionFromLog(
		const VLNV& busDefVlnv,
		const VLNV& absDefVlnv,
		const QString& logicalPortName)
	{
		emit AwmSignal2::GetInst()->signalGlobalLibraryRequestNavigateBusDefinitionAbstraction(
			busDefVlnv, absDefVlnv, logicalPortName);
	}

	void OpenTestCaseBuildDockForTc(const QString& tcName)
	{
		emit AwmSignal::GetInst()->signalSimulationTestCaseBuildSelectTc(tcName);
		emit AwmSignal2::GetInst()->signalProjectFileRequestRevealTestCase(tcName);
		emit AwmSignal2::GetInst()->signalWindowActivateProjectFileTab();
		emit AwmSignal::GetInst()->signalMenuRequestChecked(EMainMenu::Simulation_Select_Build_TestCase, true, 0);
	}

	void OpenTestCaseRegressionDockForTc(const QString& tcName)
	{
		emit AwmSignal::GetInst()->signalSimulationTestCaseRegressionSelectTc(tcName);
		emit AwmSignal2::GetInst()->signalProjectFileRequestRevealTestCase(tcName);
		emit AwmSignal2::GetInst()->signalWindowActivateProjectFileTab();
		emit AwmSignal::GetInst()->signalMenuRequestChecked(EMainMenu::Simulation_Regression_Select_TestCase, true, 0);
	}
	
}

namespace AL_ViewModel
{
	namespace TextArea
	{
		Log::Log(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
			: Base(modelMain, parent)
		{
			_LogFilter = new LogFilter(this);


			_LogFilter->setSourceModel(this->GetModelMain()->ModelTextAreaLog()->GetData().get());
		}

		const QAbstractItemModel* Log::GetModelData()
		{
			return _LogFilter;
			//return this->GetModelMain()->GetModelTextAreaLog()->GetData().get();
		}

		void Log::SetupSignal(QObject* qmlObject)
		{
			connect(qmlObject, SIGNAL(logLineDoubleClicked(int,int,QString)),
				this, SLOT(slotLogLineDoubleClicked(int,int,QString)));
		}

		// Changed: 04.11.2026 — Project Design Port Map and Abstraction Type logs open the design editor.
		void Log::slotLogLineDoubleClicked(int workType, int logType, const QString& message)
		{
			Q_UNUSED(logType);

			const EWorkType eWorkType = static_cast<EWorkType>(workType);

			if (eWorkType == EWorkType::Simulation_TestCaseBuild) {
			
				QString tcName;
				if (TC_Build_Is_Fail_Match(message, tcName)) {
					OpenTestCaseBuildDockForTc(tcName);
				}
				else if (TC_Build_Is_Success_Match(message, tcName)) {
					OpenTestCaseBuildDockForTc(tcName);
				}
			}
			else if (eWorkType == EWorkType::Simulation_TestCaseRegression) {
				QString tcName;
				if (TC_Regression_Is_Fail_Match(message, tcName)) {
					OpenTestCaseRegressionDockForTc(tcName);
				}
				else if (TC_Regression_Is_Success_Match(message, tcName)) {
					OpenTestCaseRegressionDockForTc(tcName);
				}
			}
			else if (eWorkType == EWorkType::Validator_PortMap_GlobalLibrary
				|| eWorkType == EWorkType::Validator_AbstractionType_GlobalLibrary) {
				VLNV componentVlnv;
				QString busInterfaceName;
				QString abstractionVlnv;
				QString logicalPortName;
				// Changed: 05.06.2026 — Navigate for any LogPortMapError message (unified comp/busIF suffix).
				// Changed: 10.09.2026 — AbstractionType GLib uses the same Port Map navigation.
				if (PortMap_ValidatorLog_Is_Match(
						message, componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName)) {
					OpenGlobalLibraryComponentBusInterfacePortMapFromLog(
						componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
				}
			}
			else if (eWorkType == EWorkType::Validator_PortMap_ProjectLibrary
				|| eWorkType == EWorkType::Validator_AbstractionType_ProjectLibrary) {
				VLNV componentVlnv;
				QString busInterfaceName;
				QString abstractionVlnv;
				QString logicalPortName;
				// Added: 24.08.2026 — Mirror Global PortMap log navigation for PrjLib.
				// Changed: 10.09.2026 — AbstractionType PrjLib uses the same Port Map navigation.
				if (PortMap_ValidatorLog_Is_Match(
						message, componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName)) {
					OpenProjectLibraryComponentBusInterfacePortMapFromLog(
						componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
				}
			}
			// Changed: 04.11.2026 — Project Design Port Map and Abstraction Type logs open the design editor.
			else if (eWorkType == EWorkType::Validator_PortMap_ProjectDesign
				|| eWorkType == EWorkType::Validator_AbstractionType_ProjectDesign) {
				VLNV componentVlnv;
				QString busInterfaceName;
				QString abstractionVlnv;
				QString logicalPortName;
				if (PortMap_ValidatorLog_Is_Match(
						message, componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName)) {
					OpenProjectDesignComponentBusInterfacePortMapFromLog(
						componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
				}
			}
			else if (eWorkType == EWorkType::Validator_AbstractionDefinition_GlobalLibrary) {
				VLNV absDefVlnv;
				VLNV busDefVlnv;
				QString logicalPortName;
				if (AbstractionDefinition_ValidatorLog_Is_Match(
						message, absDefVlnv, busDefVlnv, logicalPortName)) {
					OpenGlobalLibraryBusDefinitionAbstractionFromLog(
						busDefVlnv, absDefVlnv, logicalPortName);
				}
			}
			else if (eWorkType == EWorkType::Design_ProjectDesign)
			{
				VLNV componentVlnv;
				// Changed: 12.10.2026 — Read the VLNV through ViewFileList's shared warning text.
				// Changed: 12.10.2026 — Open the component named by the no-view file-set warning.
				// Project Design cache wins, then Project Library. Other log lines stay idle.
				if (AL_Behavior::IPXact::ProjectDesign::NoViewFileSetSkippedVlnv(message, &componentVlnv)
					&& !GetModelMain().isNull()
					&& !GetModelMain()->ModelProject().isNull())
				{
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> designHandler =
						GetModelMain()->ModelProject()->GetProjectDesignHandler();
					if (!designHandler.isNull() && designHandler->containsInDesignCache(componentVlnv))
					{
						emit AwmSignal::GetInst()->signalOpenComponent_ProjectDesign(componentVlnv);
					}
					else
					{
						QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler =
							GetModelMain()->ModelProject()->GetProjectLibraryHandler();
						if (!libraryHandler.isNull() && libraryHandler->contains(componentVlnv))
						{
							emit AwmSignal::GetInst()->signalOpenComponent_ProjectLibrary(componentVlnv);
						}
					}
				}
			}
		}
		
		QObject* Log::GetModelFilter()
		{
			return _LogFilter;
		}
	}

}; // end of 'namespace AL_ViewModels'

