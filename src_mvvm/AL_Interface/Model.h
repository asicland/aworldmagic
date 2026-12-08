#pragma once

#include <AL_Interface/BuildOptionsH.h>
#include <AL_Sim/Config/Item/TestBench.h>
#include <AL_Sim/Config/Item/ToolServer.h>
#include <AL_Sim/Config/Item/TestCase.h>
#include <AL_Sim/TestCase/Item/ItemList.h>

#include <functional>


namespace AL_Interface
{

    /*!
     *  @brief Base class for all model classes.
     *  
     *  Provides common functionality for model classes, including storage
     *  of the main window reference. This is the base class that both
     *  ModelGlobalLibrary and ModelMain inherit from.
     */
    class AL_INTERFACE_EXPORT ModelBase : public QObject
    {
        Q_OBJECT

    private:
        //const QMainWindow *_pMainWindow;

    protected:
        explicit ModelBase();

    public:
        //QMainWindow* GetMainWindow();

    public:
        //virtual void RegisterMainWindow(QMainWindow* mainWindow);
        virtual void ManualReload() = 0;
    };

    /*!
     *  @brief Model class for global library operations.
     *  
     *  Handles operations related to the global library, such as creating
     *  new buses and hardware components. Inherits from ModelBase and
     *  provides access to the global library handler.
     */
    class AL_INTERFACE_EXPORT ModelGlobalLibrary : public QObject
    {
        Q_OBJECT


    protected:
        explicit ModelGlobalLibrary();

    public:
        virtual QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> GetGlobalLibraryHandler() = 0;

        virtual void RegisterMainWindow(QMainWindow* mainWindow, AL_UI::DrawingBoard* designTab) = 0;
    
    signals:
        void inputMessage(QString const& message);
        void noticeMessage(QString const& message);
        void errorMessage(QString const& message);
        void undefinedMessage(QString const& message);
    };

    /*!
     *  @brief Model class for global library operations.
     *
     *  Handles operations related to the global library, such as creating
     *  new buses and hardware components. Inherits from ModelBase and
     *  provides access to the global library handler.
     */
    class AL_INTERFACE_EXPORT ModelProject : public QObject
    {
        Q_OBJECT

    protected:
        explicit ModelProject();

    public:
        virtual QSharedPointer<AL_KactusAPI::ProjectDesignHandler> GetProjectDesignHandler() = 0;
        virtual QSharedPointer<AL_AwmApi::ProjectLibraryHandler> GetProjectLibraryHandler() = 0;
        virtual QSharedPointer<QAbstractItemModel> GetSimulatonTestCaseModel() = 0;

        /*!
         * Testcase config item owned by the simulation testcase model.
         * Added: 16.11.2026
         *
         * @return Shared item. Empty until the project reload passes a config loader.
         */
        virtual QSharedPointer<AL_Sim::Config::Item::TestCase> GetSimConfigTestCase() = 0;

        /*!
         * Testcase rows owned by the simulation testcase model.
         * Added: 16.11.2026
         *
         * @return Shared item list. Empty until the project reload loads test_case.xml.
         */
        virtual QSharedPointer<AL_Sim::TestCase::ItemList> GetSimTestCaseItemList() = 0;

        /*!
         * Testbench config item owned by the simulation testbench model.
         * Added: 16.11.2026
         *
         * @return Shared item. Empty until the project reload passes a config loader.
         */
        virtual QSharedPointer<AL_Sim::Config::Item::TestBench> GetSimConfigTestBench() = 0;

        /*!
         * Tool-server config item owned by the simulation tool-server model.
         * Added: 23.11.2026
         *
         * @return Shared item. remote stays true until project reload reads awm.sim_cfg.json.
         */
        virtual QSharedPointer<AL_Sim::Config::Item::ToolServer> GetSimConfigToolServer() = 0;
        virtual QSharedPointer<QAbstractItemModel> GetPrjectListModel() = 0;
        virtual QSharedPointer<QAbstractItemModel> GetFileModel() = 0;

        virtual void RegisterMainWindow(QMainWindow* mainWindow, AL_UI::DrawingBoard* designTab) = 0;

    //signals:
    //    void signalRunComponentWizardRequested(QSharedPointer<AL_IPXACTModels::Component>, QString const&);

    //public slots:
    //    virtual void slotNewIO(VLNV const&) = 0;
    //    virtual void slotNewIP(AL_IPXACTModels::KactusAttribute::ProductHierarchy, AL_IPXACTModels::KactusAttribute::Firmness, QVector<AL_IPXACTModels::TagData>, VLNV const&, QString const&) = 0;
        
    };

    class AL_INTERFACE_EXPORT ModelFpga : public QObject
    {
        Q_OBJECT


    protected:
        explicit ModelFpga();

    public:
        virtual QSharedPointer<AL_AwmApi::FPGAHandler> GetFpgaHandler() = 0;
    };

    class AL_INTERFACE_EXPORT ModelTextAreaLog : public QObject
    {
        Q_OBJECT

    protected:
        explicit ModelTextAreaLog();

    public:
        virtual QSharedPointer<QAbstractItemModel> GetData() = 0;

        //virtual void Input(QString const& message) = 0;
        //virtual void Notice(QString const& message) = 0;
        //virtual void Error(QString const& message) = 0;
        //virtual void Undefined(QString const& message) = 0;
    };

    class AL_INTERFACE_EXPORT ModelWindow : public QObject
    {
        Q_OBJECT

    protected:
        explicit ModelWindow();

    public:
        virtual AL_UI::DrawingBoard* ActiveDesignTab() = 0;
        virtual void SetActiveDesignTab(AL_UI::DrawingBoard* designTab) = 0;
    };

    /*!
     *  @brief Main model class that provides access to all project-related handlers.
     *  
     *  This is the primary model class that provides access to project handlers,
     *  library handlers, FPGA handlers, message mediators, and the global library
     *  model. Inherits from ModelBase.
     */
    class AL_INTERFACE_EXPORT ModelMain : public QObject
    {
        Q_OBJECT

    protected:
        explicit ModelMain();

    public:
        virtual QSharedPointer<::MessageMediator> MessageMediator() = 0;

        virtual QSharedPointer<AL_Interface::ModelGlobalLibrary> ModelGlobalLibrary() = 0;
        virtual QSharedPointer<AL_Interface::ModelProject> ModelProject() = 0;
        virtual QSharedPointer<AL_Interface::ModelFpga> ModelFpga() = 0;
        virtual QSharedPointer<AL_Interface::ModelWindow> ModelWindow() = 0;
        virtual QSharedPointer<AL_Interface::ModelTextAreaLog> ModelTextAreaLog() = 0;

        virtual void RegisterMainWindow(QMainWindow *mainWindow, AL_UI::DrawingBoard* designTab) = 0;
    };

}; // end of 'namespace AL_Interface'

