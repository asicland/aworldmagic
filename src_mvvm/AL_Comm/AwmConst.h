#pragma once

class AL_COMM_EXPORT AwmConst {

private:
	const QString _DesignVlnvLibraryName_system;
	const QString _DesignVlnvLibraryName_chip;
	const QString _DesignVlnvLibraryName_platform;

	const QString _BaseLayOutName;
	const QString _AwmDataRootPath;
	const QString _AwmDataRootPath_ini;
	const QString _OrganizationName;
	const QString _UserID;
	const QString _MachineName;
	const QString _OSPlatformName;
	const bool _IsDebugMode;

	const QString _RemoteServerName;
	const QString _RemoteServerAlDkPathName;
	const QString _RemoteServerTsmcDkPathName;

public:
	static void CreateInst();
	static const AwmConst* Inst();

public:
	explicit AwmConst(const QString& baseLayOutName, const QString& awmDataRootPath, const QString& userId, const QString& machineName, const QString& osPlatformName);

public:

	virtual int getExitCode_Success() const;
	virtual int getExitCode_Fail() const;
	virtual int getExitCode_Unknown() const;

	virtual QString getAwmDebugName() const;

	//////////////////////////////////////////////////////
	//VLNV Name
	const QString& GetDesignVlnvLibraryName_system() const;
	const QString& GetDesignVlnvLibraryName_chip() const;
	const QString& GetDesignVlnvLibraryName_platform() const;

	//////////////////////////////////////////////////////
	//Argname
	virtual QString getArgName_prjpath() const;

	virtual QString getArgName_vlnv_vendor() const;
	virtual QString getArgName_vlnv_library() const;
	virtual QString getArgName_vlnv_name() const;
	virtual QString getArgName_vlnv_version() const;
	virtual QString getArgName_cpu_type() const;

	virtual QString getArgName_vlnv_design_vendor() const;
	virtual QString getArgName_vlnv_design_library() const;
	virtual QString getArgName_vlnv_design_name() const;
	virtual QString getArgName_vlnv_design_version() const;
	
	virtual QString getArgName_io_mode() const;
	virtual QString getArgName_io_display_name() const;

	virtual QString getArgName_simulation_tescase() const;

	// xml tag
	virtual QString getXmlTagName_kactus2_interfaceGraphics() const;
	virtual QString getXmlTagName_kactus2_interfaceGraphics_name() const;
	virtual QString getXmlTagName_kactus2_interfaceGraphics_position() const;
	virtual QString getXmlTagName_kactus2_interfaceGraphics_direction() const;

	//EMainMenu
	int GetEMainMenuDesignCount() const;
	EMainMenu GetEMainMenuDesignFromIdx(int idx) const;

	//ECpuType
	int GetECpuTypeCount() const;
	QString GetECpuTypeToString(ECpuType cpuType) const;
	QString GetECpuTypeToPyArgString(ECpuType cpuType) const;
	ECpuType GetECpuTypeFromString(const QString& cpuTypeString) const;
	QString ConvertECpuTypeToTemplateVendor(ECpuType cpuType) const;
	QString ConvertECpuTypeToVersion(ECpuType cpuType) const;
	
	QString ConvertEProjectMainDirectoryToName(EProjectMainDirectory eProjectMainDirectory) const;
	QString MainDirectoryName(ECpuType cpuType,EProjectMainDirectory eProjectMainDirectory) const;
	QStringList MainDirectoryNameList(ECpuType cpuType) const;
	
	QString MainDirectoryName(QString verdor, EProjectMainDirectory eProjectMainDirectory) const;
	QStringList MainDirectoryNameList(QString verdor) const;

	//WorkType
	QString ConvertEWorkTypeToString(EWorkType eWorkType) const;


	const QString& GetBaseLayOutName() const;
	const QString& GetAwmDataRootPath() const;
	const QString& GetAwmDataRootPath_ini() const;
	const QString& GetOrganizationName() const;
	const QString& GetUserID() const;
	const QString& GetMachineName() const;
	const QString& GetOsPlatformName() const;
	const bool IsDebug() const;

	/*!
	 * Fixed TCP address of the soc_awm remote server.
	 * Added: 27.11.2026
	 *
	 * This value does not follow AWM_SERVER. A missing tool_server address uses it.
	 *
	 * @return 192.168.0.81
	 */
	const QString& GetRemoveServerAddr_soc_awm() const;

	/*!
	 * Fixed TCP port of the soc_awm remote server.
	 * Added: 27.11.2026
	 *
	 * This value does not follow AWM_SERVER. A missing tool_server port uses it.
	 *
	 * @return 29830
	 */
	int GetRemoveServerPort_soc_awm() const;

	/*!
	 * Fixed TCP address of the sw02 remote server.
	 * Added: 27.11.2026
	 *
	 * This value does not follow AWM_SERVER and is not the missing-JSON fallback.
	 *
	 * @return 10.10.10.224
	 */
	const QString& GetRemoveServerAddr_sw02() const;

	/*!
	 * Fixed TCP port of the sw02 remote server.
	 * Added: 27.11.2026
	 *
	 * This value does not follow AWM_SERVER and is not the missing-JSON fallback.
	 *
	 * @return 29829
	 */
	int GetRemoveServerPort_sw02() const;

	/*!
	 *  Local AL DK root path for the current host (simulation/synthesis file lists).
	 *  Added: 05.06.2026
	 */
	virtual const QString& Get_AL_DK_PathName() const = 0;

	/*!
	 *  Local TSMC DK root path for the current host (simulation/synthesis file lists).
	 *  Added: 05.06.2026
	 */
	virtual const QString& Get_TSMC_DK_PathName() const = 0;

	/*!
	 *  Remote build server host name (soc_awm). Added: 05.06.2026
	 */
	const QString& Get_RemoteServer_Name() const;

	/*!
	 *  Remote AL DK root on soc_awm. Added: 05.06.2026
	 */
	const QString& Get_RemoteServer_AL_DK_PathName() const;

	/*!
	 *  Remote TSMC DK root on soc_awm. Added: 05.06.2026
	 */
	const QString& Get_RemoteServer_TSMC_DK_PathName() const;

};
