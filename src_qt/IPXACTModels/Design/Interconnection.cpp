#include <IPXACTModels/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: Interconnection.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 19.08.2015
//
// Description:
// Describes the ipxact:interconnection element in an IP-XACT document.
//-----------------------------------------------------------------------------

#include "Interconnection.h"



namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
// Function: Interconnection::Interconnection()
//-----------------------------------------------------------------------------
Interconnection::Interconnection(QString const name, QSharedPointer<AL_IPXACTModels::ActiveInterface> startInterface,
    QString const& displayName, QString const& description) :
NameGroup(name, displayName, description),
Extendable(),
startInterface_(startInterface),
activeInterfaces_(new QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > ()),
hierInterfaces_(new QList<QSharedPointer<HierInterface> > ()),
isPresent_()
{

}

//-----------------------------------------------------------------------------
// Function: Interconnection::Interconnection()
//-----------------------------------------------------------------------------
Interconnection::Interconnection():
NameGroup(),
Extendable(),
startInterface_(),
activeInterfaces_(new QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > ()),
hierInterfaces_(new QList<QSharedPointer<HierInterface> > ()),
isPresent_()
{

}

//-----------------------------------------------------------------------------
// Function: Interconnection::Interconnection()
//-----------------------------------------------------------------------------
Interconnection::Interconnection(const Interconnection& other) :
NameGroup(other),
Extendable(other),
startInterface_(new ActiveInterface(*other.startInterface_.data())),
activeInterfaces_(new QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > ()),
hierInterfaces_(new QList<QSharedPointer<HierInterface> > ()),
isPresent_(other.isPresent_)
{
    foreach (QSharedPointer<AL_IPXACTModels::ActiveInterface> singleInterface, *other.activeInterfaces_)
    {
        if(singleInterface)
        {
            QSharedPointer<AL_IPXACTModels::ActiveInterface> copy =
                QSharedPointer<AL_IPXACTModels::ActiveInterface>(new ActiveInterface(*singleInterface.data()));
            activeInterfaces_->append(copy);
        }
    }

    foreach (QSharedPointer<HierInterface> singleInterface, *other.hierInterfaces_)
    {
        if (singleInterface)
        {
            QSharedPointer<HierInterface> copy =
                QSharedPointer<HierInterface>(new HierInterface(*singleInterface.data()));
            hierInterfaces_->append(copy);
        }
    }
}

//-----------------------------------------------------------------------------
// Function: Interconnection::~Interconnection()
//-----------------------------------------------------------------------------
Interconnection::~Interconnection()
{
    startInterface_.clear();
    activeInterfaces_.clear();
    hierInterfaces_.clear();
}

//-----------------------------------------------------------------------------
// Function: Interconnection::operator=()
//-----------------------------------------------------------------------------
Interconnection& Interconnection::operator=( const Interconnection& other)
{
    if (this != &other)
    {
        NameGroup::operator=(other);
        Extendable::operator=(other);

        isPresent_ = other.isPresent_;

        startInterface_.clear();
        startInterface_ = QSharedPointer<AL_IPXACTModels::ActiveInterface>(new ActiveInterface(*other.startInterface_.data()));

        activeInterfaces_->clear();
        foreach (QSharedPointer<AL_IPXACTModels::ActiveInterface> singleInterface, *other.activeInterfaces_)
        {
            if(singleInterface)
            {
                QSharedPointer<AL_IPXACTModels::ActiveInterface> copy =
                    QSharedPointer<AL_IPXACTModels::ActiveInterface>(new ActiveInterface(*singleInterface.data()));
                activeInterfaces_->append(copy);
            }
        }

        hierInterfaces_->clear();
        foreach (QSharedPointer<HierInterface> singleInterface, *other.hierInterfaces_)
        {
            if (singleInterface)
            {
                QSharedPointer<HierInterface> copy =
                    QSharedPointer<HierInterface>(new HierInterface(*singleInterface.data()));
                hierInterfaces_->append(copy);
            }
        }
    }

    return *this;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::isOffPage()
//-----------------------------------------------------------------------------
bool Interconnection::isOffPage() const
{
    foreach (QSharedPointer<VendorExtension> extension, *getVendorExtensions())
    {
        if (extension->type().compare(QLatin1String("kactus2:offPage")) == 0)
        {
            return true;
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::setOffPage()
//-----------------------------------------------------------------------------
void Interconnection::setOffPage(bool offpage)
{
    foreach (QSharedPointer<VendorExtension> extension, *getVendorExtensions())
    {
        if (extension->type().compare(QLatin1String("kactus2:offPage")) == 0)
        {
            getVendorExtensions()->removeAll(extension);
            break;
        }
    }

    if (offpage)
    {
        QSharedPointer<Kactus2Placeholder> offPageExtension(
            new Kactus2Placeholder(QStringLiteral("kactus2:offPage")));
        getVendorExtensions()->append(offPageExtension);
    }
}

//-----------------------------------------------------------------------------
// Function: Interconnection::getStartInterface()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::ActiveInterface> Interconnection::getStartInterface() const
{
    return startInterface_;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::setStartInterface()
//-----------------------------------------------------------------------------
void Interconnection::setStartInterface(QSharedPointer<AL_IPXACTModels::ActiveInterface> newStartInterface)
{
    startInterface_ = newStartInterface;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::getActiveInterfaces()
//-----------------------------------------------------------------------------
QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > > Interconnection::getActiveInterfaces() const
{
    return activeInterfaces_;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::getHierInterfaces()
//-----------------------------------------------------------------------------
QSharedPointer<QList<QSharedPointer<HierInterface> > > Interconnection::getHierInterfaces() const
{
    return hierInterfaces_;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::getIsPresent()
//-----------------------------------------------------------------------------
QString Interconnection::getIsPresent() const
{
    return isPresent_;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::setIsPresent()
//-----------------------------------------------------------------------------
void Interconnection::setIsPresent(QString const& newIsPresent)
{
    isPresent_ = newIsPresent;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::hasInterfaceReferencing()
//-----------------------------------------------------------------------------
bool Interconnection::hasInterfaceReferencingComponent(QString const& instanceName, 
    QString const& busInterfaceName) const
{
    if (startInterface_->getComponentReference() == instanceName &&
        startInterface_->getBusReference() == busInterfaceName)
    {
        return true;
    }

    foreach (QSharedPointer<AL_IPXACTModels::ActiveInterface> singleInterface, *activeInterfaces_)
    {
        if (singleInterface->getComponentReference() == instanceName &&
            singleInterface->getBusReference() == busInterfaceName)
        {
            return true;
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: Interconnection::changeInterfaceComponentReferences()
//-----------------------------------------------------------------------------
void Interconnection::changeInterfaceComponentReferences(QString const& oldComponent, QString const& newComponent)
{
    if (startInterface_ && startInterface_->getComponentReference() == oldComponent)
    {
        startInterface_->setComponentReference(newComponent);
    }
    foreach (QSharedPointer<AL_IPXACTModels::ActiveInterface> currentInterface, *activeInterfaces_)
    {
        if (currentInterface->getComponentReference().compare(oldComponent) == 0)
        {
            currentInterface->setComponentReference(newComponent);
        }
    }
}

} // namespace AL_IPXACTModels
