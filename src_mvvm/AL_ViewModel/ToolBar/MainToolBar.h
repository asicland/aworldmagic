#pragma once

#include <AL_ViewModel/Base.h>


namespace AL_ViewModel
{
    class AL_VIEWMODEL_EXPORT MainToolBar : public Base
    {
        Q_OBJECT

    public:
        explicit MainToolBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

        virtual const QAbstractItemModel* GetModelData();
        virtual void SetupSignal(QObject* qmlObject);

        // Changed: 04.11.2026 — Draw-mode check buttons use the same window id.
        /*!
         * Remember which window owns this toolbar.
         * Added: 02.11.2026
         *
         * Design clicks (Add Column, zoom, Verilog generator) and draw-mode
         * checks apply to that window's current tab. Zero selects the primary
         * MainWindow board.
         *
         * @param [in] toolBarHostId QMainWindow pointer stored as quintptr.
         */
        void SetToolBarHostId(quintptr toolBarHostId);

    private:
        //! QMainWindow that owns this toolbar, or 0 for the primary board. Added: 02.11.2026
        quintptr _ToolBarHostId = 0;
    
    private slots:
        void slotNormalButtonClicked(int);

        void slotDesignWidgetZoomChanged();
        void slotDesignButtonChecked(int, bool);
        void slotDesignButtonClicked(int);
        
    };

};

