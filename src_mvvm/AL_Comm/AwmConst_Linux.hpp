#pragma once

class AL_COMM_EXPORT AwmConst_Linux : public AwmConst {

private:
	//! Local AL DK root (soc_awm vs dev host). Added: 05.06.2026
	const QString _AlDkPathName;
	//! Local TSMC DK root (soc_awm vs dev host). Added: 05.06.2026
	const QString _TsmcDkPathName;

public:
	explicit AwmConst_Linux();

	const QString& Get_AL_DK_PathName() const override final;
	const QString& Get_TSMC_DK_PathName() const override final;
};
