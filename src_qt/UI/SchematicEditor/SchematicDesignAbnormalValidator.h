#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignAbnormalIssue.h>
#include <UI/SchematicEditor/SchematicDl1OpenContext.h>



class ActiveInterface;
class BusInterface;
class Component;
class ComponentInstance;
class Design;
class HierInterface;
class Interconnection;
class Port;
class PortMap;
class Transactional;
class Wire;



namespace AL_UI
{
    class SchematicDesignAbnormalValidator
    {
    public:
        SchematicDesignAbnormalValidationResult validatePreOpen(const SchematicDl1OpenContext& context) const;
    };
}



