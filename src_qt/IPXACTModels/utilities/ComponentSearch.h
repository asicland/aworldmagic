////-----------------------------------------------------------------------------
// File: ComponentSearch.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 26.06.2018
//
// Description:
// Utilities for searching items in Component.
//-----------------------------------------------------------------------------

#pragma once








namespace AL_IPXACTModels
{
    class Component;
	class View;
	class ComponentInstantiation;

    //-----------------------------------------------------------------------------
    //! Utilities for searching items in Component.
    //-----------------------------------------------------------------------------
    namespace ComponentSearch
    {
        AL_IPXACTModels_EXPORT VLNV findDesignReference(QSharedPointer<Component> component, QString const& viewName);

        AL_IPXACTModels_EXPORT VLNV findDesignReference(QSharedPointer<Component> component, QSharedPointer<View> view);

        AL_IPXACTModels_EXPORT VLNV findDesignConfigurationReference(QSharedPointer<Component> component, QSharedPointer<View> view);

        AL_IPXACTModels_EXPORT QSharedPointer<View> findView(QSharedPointer<Component> component, QString const& viewName);

        AL_IPXACTModels_EXPORT QSharedPointer<ComponentInstantiation> findComponentInstantiation(QSharedPointer<Component> component,
            QString const& viewName);
    }; // namespace ComponentSearch

} // namespace AL_IPXACTModels

//-----------------------------------------------------------------------------

