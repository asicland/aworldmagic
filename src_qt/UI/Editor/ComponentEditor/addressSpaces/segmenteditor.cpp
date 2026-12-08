#include <UI/BuildOptions.h>

#include "segmenteditor.h"
#include "SegmentDelegate.h"
#include "SegmentColumns.h"
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/memoryMaps/ExpressionProxyModel.h>
#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/AddressSpace.h>
#include <IPXACTModels/Component/Segment.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: segmenteditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 22.02.2012
//
// Description:
// The editor to edit the segments of an address space.
//-----------------------------------------------------------------------------






//-----------------------------------------------------------------------------
// Function: SegmentEditor::SegmentEditor()
//-----------------------------------------------------------------------------
SegmentEditor::SegmentEditor(QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace, QSharedPointer<AL_IPXACTModels::Component> component,
                             QString const& componentPath, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
                             QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
                             QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, QWidget *parent ):
QGroupBox(tr("Segments"), parent),
view_(this),
model_(addrSpace->getSegments(), parameterFinder, expressionFormatter, this),
component_(component)
{
    model_.setExpressionParser(expressionParser);

	connect(&model_, SIGNAL(signalContentChanged()), this, SIGNAL(signalContentChanged()), Qt::UniqueConnection);
	connect(&model_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
		this, SIGNAL(signalContentChanged()), Qt::UniqueConnection);
	connect(&model_, SIGNAL(errorMessage(const QString&)),
		this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
	connect(&model_, SIGNAL(noticeMessage(const QString&)),
		this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);

	connect(&model_, SIGNAL(segmentAdded(QSharedPointer<AL_IPXACTModels::Segment>)),
		this, SIGNAL(segmentAdded(QSharedPointer<AL_IPXACTModels::Segment>)), Qt::UniqueConnection);
	connect(&model_, SIGNAL(segmentRemoved(const QString&)),
		this, SIGNAL(segmentRemoved(const QString&)), Qt::UniqueConnection);
	connect(&model_, SIGNAL(segmentRenamed(const QString&, const QString&)),
		this, SIGNAL(segmentRenamed(const QString&, const QString&)), Qt::UniqueConnection);
	connect(&model_, SIGNAL(segmentChanged(QSharedPointer<AL_IPXACTModels::Segment>)),
		this, SIGNAL(segmentChanged(QSharedPointer<AL_IPXACTModels::Segment>)), Qt::UniqueConnection);

	connect(&view_, SIGNAL(signalAddItem(const QModelIndex&)),
		&model_, SLOT(slotAddItem(const QModelIndex&)), Qt::UniqueConnection);
	connect(&view_, SIGNAL(signalRemoveItem(const QModelIndex&)),
		&model_, SLOT(slotRemoveItem(const QModelIndex&)), Qt::UniqueConnection);

	QString defPath = QString("%1/segmentList.csv").arg(componentPath);
	view_.SetDefaultCsvExportPath(defPath);
	view_.setAllowImportExport(true);

	view_.setSortingEnabled(true);
	view_.setItemsDraggable(false);
    view_.setAllowElementCopying(true);

    ComponentParameterModel* completionModel = new ComponentParameterModel(parameterFinder, this);
    completionModel->setExpressionParser(expressionParser);

    ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
    parameterCompleter->setModel(completionModel);
	view_.setItemDelegate(new SegmentDelegate(parameterCompleter, parameterFinder, this));

    ExpressionProxyModel* proxy = new ExpressionProxyModel(expressionParser, this);
    proxy->setColumnToAcceptExpressions(SegmentColumns::OFFSET);
    proxy->setColumnToAcceptExpressions(SegmentColumns::RANGE);
    proxy->setColumnToAcceptExpressions(SegmentColumns::IS_PRESENT);

	proxy->setSourceModel(&model_);
	view_.setModel(proxy);

	view_.sortByColumn(1, Qt::AscendingOrder);

	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(&view_);

    connect(view_.itemDelegate(), SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
    connect(view_.itemDelegate(), SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

    connect(&model_, SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
    connect(&model_, SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);

    connect(&view_, SIGNAL(copyRows(QModelIndexList)),
        &model_, SLOT(slotCopyRows(QModelIndexList)), Qt::UniqueConnection);
    connect(&view_, SIGNAL(pasteRows()), &model_, SLOT(slotPasteRows()), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: SegmentEditor::~SegmentEditor()
//-----------------------------------------------------------------------------
SegmentEditor::~SegmentEditor()
{

}

//-----------------------------------------------------------------------------
// Function: SegmentEditor::refresh()
//-----------------------------------------------------------------------------
void SegmentEditor::refresh()
{
	view_.update();
	view_.sortByColumn(1, Qt::AscendingOrder);
}

} // namespace AL_UI
