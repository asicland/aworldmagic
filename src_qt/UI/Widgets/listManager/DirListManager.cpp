#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: DirListManager.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 04.02.2011
//
// Description:
// DirListManager can be used to manage a list of relative directory paths.
//-----------------------------------------------------------------------------

#include "DirListManager.h"
#include "DirListManagerModel.h"

#include <UI/Delegates/LineEditDelegate/LineEditDelegate.h>



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: dirlistmanager::DirListManager()
    //-----------------------------------------------------------------------------
    // Changed: 08.12.2026 — Store the Global Library component XML path for REPO_* checks.
    DirListManager::DirListManager(QString const& title, QString const& basePath, QWidget *parent,
        QString const& componentXmlPath) :
    ListManager(title, parent), 
        basePath_(basePath),
        _ComponentXmlPath(componentXmlPath)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: dirlistmanager::~DirListManager()
    //-----------------------------------------------------------------------------
    DirListManager::~DirListManager()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: dirlistmanager::initialize()
    //-----------------------------------------------------------------------------
    void DirListManager::initialize( const QStringList& items /*= QStringList()*/ )
    {
        // remove the previous model and view if there are one
        if (model_)
        {
            delete model_;
            model_ = 0;
        }

        if (view_)
        {
            delete view_;
            view_ = 0;
        }

        // create new model and view
        // Changed: 08.12.2026 — Pass the component XML so Global Library REPO_* is not the project root.
        model_ = new DirListManagerModel(basePath_, items, this, _ComponentXmlPath);

        view_ = new EditableListView(this);

        // the signals from the view
        connect(view_, SIGNAL(removeItem(const QModelIndex&)),
            model_, SLOT(remove(const QModelIndex&)), Qt::UniqueConnection);

        connect(view_, SIGNAL(addItem(const QModelIndex&)),
            model_, SLOT(addItem(const QModelIndex&)), Qt::UniqueConnection);

        connect(view_, SIGNAL(moveItem(const QModelIndex&, const QModelIndex&)),
            model_, SLOT(moveItem(const QModelIndex&, const QModelIndex&)), Qt::UniqueConnection);

        // the signals from the model
        connect(model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);

        connect(model_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
            this, SIGNAL(contentChanged()), Qt::UniqueConnection);

        QLayout* topLayout = layout();

        if (topLayout == 0)
        {
            // the top layout of the widget
            topLayout = new QHBoxLayout(this);
        }

        // add the view on the left side
        topLayout->addWidget(view_);

        // connect the model to the view
        view_->setModel(model_);

        view_->setItemDelegate(new LineEditDelegate(this));
    }

}; // end of 'namespace AL_UI'

