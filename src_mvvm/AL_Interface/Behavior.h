#pragma once

#include <AL_Interface/BuildOptionsH.h>
#include <AL_Interface/Model.h>

#include <AL_Interface/Behavior_IPXact.h>
#include <AL_Interface/Behavior_TextParser.h>
#include <AL_Interface/Behavior_DesignToIPXact.h>
#include <AL_Interface/Behavior_IPXActModels.h>
#include <AL_Interface/Behavior_Archive.h>

namespace AL_Interface
{
    class AL_INTERFACE_EXPORT Behavior : public QObject
    {
        Q_OBJECT

    public:
        explicit Behavior();
    };

    class AL_INTERFACE_EXPORT BehaviorPython : public Behavior
    {
    public:
        explicit BehaviorPython();

    //Interface Method
    public:
        virtual void Run() = 0;
        virtual bool IsFinish() = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorMass : public Behavior
    {
        Q_OBJECT

    public:
        virtual bool RunSync() = 0;
        virtual bool RunAsync() = 0;
        virtual bool IsFinish() = 0;
        virtual bool Break() = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorClient : public BehaviorMass
    {
        Q_OBJECT

    public:
        explicit BehaviorClient();
        
    public:
        virtual bool ResulutStringList(QStringList& resultList) = 0;
    };

    class AL_INTERFACE_EXPORT BehaviorProject : public BehaviorMass
    {
        Q_OBJECT

    public:
        explicit BehaviorProject();

    public:
        //virtual bool RunAsync() = 0;
        //virtual bool IsFinish() = 0;
    };
    

}; // end of 'namespace AL_Interface'

