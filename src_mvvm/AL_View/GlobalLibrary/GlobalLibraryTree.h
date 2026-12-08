#pragma once

#include <AL_View/BuildOptionsH.h>
#include <AL_View/Base.h>

namespace AL_View
{
	class AL_VIEW_EXPORT GlobalLibraryTree : public Base
	{
		Q_OBJECT

	private:

	public:
		GlobalLibraryTree(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget *parent);

#if 0
	signals:
		//! Emitted when a library item identifying single vlnv is selected.
		//void itemSelected(const VLNV& vlnv);

	public slots:
		void onLeafItemClicked(int row, int column, QVariant modelData);

	private:
		//void SetupConnections(AL_KactusAPI::LibraryTreeModel* dataModel);
#endif
	};

}

