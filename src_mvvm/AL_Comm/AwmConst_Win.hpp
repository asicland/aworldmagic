#pragma once

class AL_COMM_EXPORT AwmConst_Win : public AwmConst {

private:
	//! Local AL DK root on Windows (remote-style path for file lists). Added: 05.06.2026
	const QString _AlDkPathName;
	//! Local TSMC DK root on Windows. Added: 05.06.2026
	const QString _TsmcDkPathName;

public:
	explicit AwmConst_Win();

	const QString& Get_AL_DK_PathName() const override final;
	const QString& Get_TSMC_DK_PathName() const override final;
};
