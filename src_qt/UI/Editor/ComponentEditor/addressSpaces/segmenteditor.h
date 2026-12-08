#pragma once

#include <UI/BuildOptionsH.h>

#include "segmentsmodel.h"
#include <UI/Views/EditableTableView/EditableTableView.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: segmenteditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 22.02.2012
//
// Description:
// The editor to edit the segments of an address space.
//-----------------------------------------------------------------------------





//-----------------------------------------------------------------------------
//! The editor to edit the segments of an address space.
//-----------------------------------------------------------------------------
class SegmentEditor : public QGroupBox
{
	Q_OBJECT

public:

    /*!
     *  The constructor
     *
     *    @param [in] addrSpace               The address space whose segments are edited.
     *    @param [in] component               The component being edited.
     *    @param [in] componentPath           The path to component xml file.
     *    @param [in] parameterFinder         Finder for available parameter names.
     *    @param [in] expressionParser        Parser for expressions.
     *    @param [in] expressionFormatter     Formatter for expressions.
     *    @param [in] parent                  Pointer to the owner of this editor.
	 */
	SegmentEditor(QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace, 
		QSharedPointer<AL_IPXACTModels::Component> component,
        QString const& componentPath,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
		QWidget *parent);
	
	//! The destructor.
	virtual ~SegmentEditor();

	/*!
     *  Read the settings from the address space to the editor.
	 */
	void refresh();

signals:

	//! Emitted when the contents of the editor change.
	void signalContentChanged();

	//! Print an error message to the user.
	void errorMessage(const QString& msg);

	//! Print a notification to the user.
	void noticeMessage(const QString& msg);

	//! Emitted when a new segment is added to the address space.
	void segmentAdded(QSharedPointer<AL_IPXACTModels::Segment> segment);

	//! Emitted when a segment is removed from the address space.
	void segmentRemoved(const QString& segmentName);

	//! Emitted when a segment is renamed.
	void segmentRenamed(const QString& oldName, const QString& newName);

	//! Emitted when the range or offset of a segment has changed.
	void segmentChanged(QSharedPointer<AL_IPXACTModels::Segment> segment);

    /*!
     *  Increase the amount of references to a parameter with a matching id.
     *
     *    @param [in] id      Id of the parameter, whose references are being increased.
     */
    void increaseReferences(QString id);

    /*!
     *  Decrease the amount of references to a parameter with a matching id.
     *
     *    @param [in] id      Id of the parameter, whose references are being increased.
     */
    void decreaseReferences(QString id);

private:

	//! No copying. No assignment.
	SegmentEditor(const SegmentEditor& other);
	SegmentEditor& operator=(const SegmentEditor& other);

	//! The view to display the segments.
	AL_UI_BASE::EditableTableView view_;

	//! The model that contains the segments.
	SegmentsModel model_;

	//! Pointer to the component being edited.
	QSharedPointer<AL_IPXACTModels::Component> component_;
};


} // namespace AL_UI
