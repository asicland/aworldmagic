#include <AL_Behavior/BuildOptions.h>

#include <AL_Behavior/IPXActModels/Sdc.h>
#include <AWorldMagicAPI/ProjectLibraryHandler.h>
#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/common/GenericVendorExtension.h>
#include <IPXACTModels/designConfiguration/DesignConfiguration.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		namespace XmlPin = AL_Sim::SDC::Property_in_DesignXml;

		namespace
		{
			namespace Local
			{
				QString const AwmPrefix = QStringLiteral("awm");
				QString const AwmNamespaceUri = QStringLiteral("http://www.asicland.com/XMLSchema/awm");
				// Changed: 12.12.2026 — RST_SYNC_FF_OBJ and IDEAL_NET_OBJ follow the five clock lists.
				QStringList const ListOrder = {
					QStringLiteral("CLK_IN_INFO"),
					QStringLiteral("CMU_DIV_SRC_INFO"),
					QStringLiteral("CMU_DIV_INFO"),
					QStringLiteral("CMU_OUT_SRC_INFO"),
					QStringLiteral("CMU_OUT_INFO"),
					QStringLiteral("RST_SYNC_FF_OBJ"),
					QStringLiteral("IDEAL_NET_OBJ")
				};

				//-----
				// Function: Local::IsNamed()
				// Date: 10.12.2026
				// Matches a local name stored either as "item" or "awm:item".
				//-----
				bool IsNamed(AL_IPXACTModels::GenericVendorExtension const* node, QString const& localName)
				{
					if (node == nullptr)
					{
						return false;
					}

					if (node->name() == localName && (node->nameSpace().isEmpty() || node->nameSpace() == AwmPrefix))
					{
						return true;
					}

					return node->name() == AwmPrefix + QLatin1Char(':') + localName;
				}

				//-----
				// Function: Local::ListIndex()
				// Date: 10.12.2026
				// Returns the awm:sdc child order, or -1 when the node is not a list.
				//-----
				int ListIndex(AL_IPXACTModels::GenericVendorExtension const* node)
				{
					for (int index = 0; index < ListOrder.size(); ++index)
					{
						if (IsNamed(node, ListOrder.at(index)))
						{
							return index;
						}
					}

					return -1;
				}

				//-----
				// Function: Local::MakeAwmNode()
				// Date: 10.12.2026
				// Creates an awm-prefixed extension. The parent deletes it.
				//-----
				AL_IPXACTModels::GenericVendorExtension* MakeAwmNode(
					QString const& localName,
					AL_IPXACTModels::GenericVendorExtension* parent)
				{
					auto* node = new AL_IPXACTModels::GenericVendorExtension();
					node->setNameSpace(AwmPrefix);
					node->setName(localName);
					node->setParent(parent);
					return node;
				}

				//-----
				// Function: Local::FindSdc()
				// Date: 10.12.2026
				// Returns the design's awm:sdc extension, or null.
				//-----
				QSharedPointer<AL_IPXACTModels::GenericVendorExtension> FindSdc(
					QSharedPointer<AL_IPXACTModels::Design const> const& design)
				{
					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::VendorExtension>>> extensions =
						design->getVendorExtensions();
					if (extensions.isNull())
					{
						return QSharedPointer<AL_IPXACTModels::GenericVendorExtension>();
					}

					for (QSharedPointer<AL_IPXACTModels::VendorExtension> const& extension : *extensions)
					{
						QSharedPointer<AL_IPXACTModels::GenericVendorExtension> generic =
							extension.dynamicCast<AL_IPXACTModels::GenericVendorExtension>();
						if (IsNamed(generic.data(), QStringLiteral("sdc")))
						{
							return generic;
						}
					}

					return QSharedPointer<AL_IPXACTModels::GenericVendorExtension>();
				}

				//-----
				// Function: Local::EnsureSdc()
				// Date: 10.12.2026
				// Returns awm:sdc, creating it with the awm namespace URI when missing.
				//-----
				QSharedPointer<AL_IPXACTModels::GenericVendorExtension> EnsureSdc(
					QSharedPointer<AL_IPXACTModels::Design> const& design)
				{
					QSharedPointer<AL_IPXACTModels::GenericVendorExtension> sdc = FindSdc(design);
					if (!sdc.isNull())
					{
						return sdc;
					}

					sdc = QSharedPointer<AL_IPXACTModels::GenericVendorExtension>(
						new AL_IPXACTModels::GenericVendorExtension());
					sdc->setNameSpace(AwmPrefix);
					sdc->setName(QStringLiteral("sdc"));
					sdc->setAttributeValue(QStringLiteral("xmlns:awm"), AwmNamespaceUri);
					design->getVendorExtensions()->append(sdc);
					return sdc;
				}

				//-----
				// Function: Local::EnsureList()
				// Date: 10.12.2026
				// Returns one SDC list, inserting a missing list in document order.
				//-----
				AL_IPXACTModels::GenericVendorExtension* EnsureList(
					AL_IPXACTModels::GenericVendorExtension* sdc,
					QString const& listName)
				{
					QVector<AL_IPXACTModels::GenericVendorExtension*>& children = sdc->getChildExtensions();
					for (AL_IPXACTModels::GenericVendorExtension* child : children)
					{
						if (IsNamed(child, listName))
						{
							return child;
						}
					}

					int const order = ListOrder.indexOf(listName);
					int insertAt = children.size();
					for (int index = 0; index < children.size(); ++index)
					{
						int const childOrder = ListIndex(children.at(index));
						if (childOrder >= 0 && order >= 0 && childOrder > order)
						{
							insertAt = index;
							break;
						}
					}

					AL_IPXACTModels::GenericVendorExtension* list = MakeAwmNode(listName, sdc);
					children.insert(insertAt, list);
					return list;
				}

				//-----
				// Function: Local::SetAttribute()
				// Date: 10.12.2026
				// Writes one attribute. Returns true when the stored value changes.
				//-----
				bool SetAttribute(
					AL_IPXACTModels::GenericVendorExtension* item,
					QString const& name,
					QString const& value)
				{
					if (item->attributeValue(name) == value)
					{
						return false;
					}

					item->setAttributeValue(name, value);
					return true;
				}

				//-----
				// Function: Local::FindList()
				// Date: 10.12.2026
				// Returns one SDC list. Does not create a missing list.
				//-----
				AL_IPXACTModels::GenericVendorExtension* FindList(
					AL_IPXACTModels::GenericVendorExtension* sdc,
					QString const& listName)
				{
					if (sdc == nullptr)
					{
						return nullptr;
					}

					for (AL_IPXACTModels::GenericVendorExtension* child : sdc->getChildExtensions())
					{
						if (IsNamed(child, listName))
						{
							return child;
						}
					}

					return nullptr;
				}

				//-----
				// Function: Local::MegaHertz()
				// Date: 10.12.2026
				// Parses freqMHz. A blank or non-numeric attribute is 0.
				//-----
				float MegaHertz(QString const& text)
				{
					bool ok = false;
					float const value = text.toFloat(&ok);
					if (!ok)
					{
						return 0.0f;
					}

					return value;
				}

				//-----
				// Function: Local::WholeNumber()
				// Date: 10.12.2026
				// Parses sourceIdx and divide. A blank or non-numeric attribute is 0.
				//-----
				int WholeNumber(QString const& text)
				{
					bool ok = false;
					int const value = text.toInt(&ok);
					if (!ok)
					{
						return 0;
					}

					return value;
				}

				//-----
				// Function: Local::EmptyFacade()
				// Changed: 12.12.2026 — The reset-sync pin and the ideal-network pin are also null.
				// Changed: 11.12.2026 — Return FacadeOnePhysicalPin with a null ClockPin and five null rows.
				// Date: 10.12.2026
				// Facade with five null rows. The pointer itself is not null.
				//-----
				QSharedPointer<XmlPin::FacadeOnePhysicalPin> EmptyFacade()
				{
					return AL_Sim::Factory::CreateSdcPropertyFacade(
						QSharedPointer<XmlPin::ClockPin>(),
						QSharedPointer<XmlPin::ClkInInfo>(),
						QSharedPointer<XmlPin::CmuDivInfo>(),
						QSharedPointer<XmlPin::CmuDivSrcInfo>(),
						QSharedPointer<XmlPin::CmuOutInfo>(),
						QSharedPointer<XmlPin::CmuOutSrcInfo>(),
						QSharedPointer<XmlPin::RstSyncFfObj>(),
						QSharedPointer<XmlPin::IdealNetObj>());
				}

				//-----
				// Function: Local::FindItem()
				// Changed: 14.12.2026 — An empty busRef matches a stored busRef. Reset and ideal-net items keep their bus name.
				// Date: 10.12.2026
				// Finds an awm:item with the same four port-map keys.
				//-----
				AL_IPXACTModels::GenericVendorExtension* FindItem(
					AL_IPXACTModels::GenericVendorExtension* list,
					QString const& componentRef,
					QString const& busRef,
					QString const& logicalPort,
					QString const& physicalPort)
				{
					// Changed: 10.12.2026 — A missing list has no item. ReadPortMap passes a null list.
					if (list == nullptr)
					{
						return nullptr;
					}

					for (AL_IPXACTModels::GenericVendorExtension* child : list->getChildExtensions())
					{
						if (!IsNamed(child, QStringLiteral("item")))
						{
							continue;
						}

						// Changed: 14.12.2026 — Compare busRef only when the caller supplies one.
						bool const busMatches = busRef.isEmpty()
							|| child->attributeValue(QStringLiteral("busRef")) == busRef;
						if (child->attributeValue(QStringLiteral("componentRef")) == componentRef
							&& busMatches
							&& child->attributeValue(QStringLiteral("logicalPort")) == logicalPort
							&& child->attributeValue(QStringLiteral("physicalPort")) == physicalPort)
						{
							return child;
						}
					}

					return nullptr;
				}

				//-----
				// Function: Local::ObjectInstanceHier()
				// Date: 10.12.2026
				// Builds instanceName/physicalPort. A null instance keeps the port text.
				//-----
				QString ObjectInstanceHier(
					AL_IPXACTModels::ComponentInstance* componentInstance,
					QString const& physicalPort)
				{
					if (componentInstance == nullptr)
					{
						return physicalPort;
					}

					return componentInstance->getInstanceName() + QLatin1Char('/') + physicalPort;
				}

				//-----
				// Function: Local::ComponentRef()
				// Date: 10.12.2026
				// Instance name, or @top when the port map has no component instance.
				//-----
				QString ComponentRef(AL_IPXACTModels::ComponentInstance* componentInstance)
				{
					if (componentInstance == nullptr)
					{
						return QStringLiteral("@top");
					}

					return componentInstance->getInstanceName();
				}

				//-----
				// Function: Local::UpsertItem()
				// Changed: 11.12.2026 — Store pinRef. clockName, objectType, and objectInstanceHier stay on awm:clockPin.
				// Date: 10.12.2026
				// Replaces matching port-map attributes or appends one awm:item.
				//-----
				bool UpsertItem(
					AL_IPXACTModels::GenericVendorExtension* sdc,
					QString const& listName,
					QString const& componentRef,
					QString const& busRef,
					QString const& logicalPort,
					QString const& physicalPort,
					QString const& pinRef,
					QVector<QPair<QString, QString>> const& fields)
				{
					AL_IPXACTModels::GenericVendorExtension* list = EnsureList(sdc, listName);
					AL_IPXACTModels::GenericVendorExtension* item = FindItem(
						list, componentRef, busRef, logicalPort, physicalPort);
					bool changed = false;
					if (item == nullptr)
					{
						item = MakeAwmNode(QStringLiteral("item"), list);
						list->getChildExtensions().append(item);
						changed = true;
					}

					changed = SetAttribute(item, QStringLiteral("componentRef"), componentRef) || changed;
					// Changed: 14.12.2026 — Keep a stored busRef when the facade busRef is empty.
					QString storedBusRef = busRef;
					if (busRef.isEmpty() && !item->attributeValue(QStringLiteral("busRef")).isEmpty())
					{
						storedBusRef = item->attributeValue(QStringLiteral("busRef"));
					}
					changed = SetAttribute(item, QStringLiteral("busRef"), storedBusRef) || changed;
					changed = SetAttribute(item, QStringLiteral("logicalPort"), logicalPort) || changed;
					changed = SetAttribute(item, QStringLiteral("physicalPort"), physicalPort) || changed;
					changed = SetAttribute(item, QStringLiteral("pinRef"), pinRef) || changed;
					for (QPair<QString, QString> const& field : fields)
					{
						changed = SetAttribute(item, field.first, field.second) || changed;
					}

					return changed;
				}

				//-----
				// Function: Local::UpsertMarkedItem()
				// Date: 12.12.2026
				// Replaces matching port-map attributes or appends one marked pin item. pinRef is not stored.
				//-----
				bool UpsertMarkedItem(
					AL_IPXACTModels::GenericVendorExtension* sdc,
					QString const& listName,
					QString const& componentRef,
					QString const& busRef,
					QString const& logicalPort,
					QString const& physicalPort,
					QVector<QPair<QString, QString>> const& fields)
				{
					AL_IPXACTModels::GenericVendorExtension* list = EnsureList(sdc, listName);
					AL_IPXACTModels::GenericVendorExtension* item = FindItem(
						list, componentRef, busRef, logicalPort, physicalPort);
					bool changed = false;
					if (item == nullptr)
					{
						item = MakeAwmNode(QStringLiteral("item"), list);
						list->getChildExtensions().append(item);
						changed = true;
					}

					changed = SetAttribute(item, QStringLiteral("componentRef"), componentRef) || changed;
					// Changed: 14.12.2026 — Keep a stored busRef when the facade busRef is empty.
					QString storedBusRef = busRef;
					if (busRef.isEmpty() && !item->attributeValue(QStringLiteral("busRef")).isEmpty())
					{
						storedBusRef = item->attributeValue(QStringLiteral("busRef"));
					}
					changed = SetAttribute(item, QStringLiteral("busRef"), storedBusRef) || changed;
					changed = SetAttribute(item, QStringLiteral("logicalPort"), logicalPort) || changed;
					changed = SetAttribute(item, QStringLiteral("physicalPort"), physicalPort) || changed;
					for (QPair<QString, QString> const& field : fields)
					{
						changed = SetAttribute(item, field.first, field.second) || changed;
					}

					return changed;
				}

				//-----
				// Function: Local::LoadClockPins()
				// Date: 11.12.2026
				// Copies awm:clockPin children in document order. The design XML is not changed.
				//-----
				XmlPin::ClockPins LoadClockPins(AL_IPXACTModels::GenericVendorExtension* sdc)
				{
					XmlPin::ClockPins pins;
					if (sdc == nullptr)
					{
						return pins;
					}

					for (AL_IPXACTModels::GenericVendorExtension* child : sdc->getChildExtensions())
					{
						if (!IsNamed(child, QStringLiteral("clockPin")))
						{
							continue;
						}

						// Changed: 14.12.2026 — clockName is the pin identifier. Do not read id.
						pins.Add(AL_Sim::Factory::CreateSdcPropertyClockPin(
							child->attributeValue(QStringLiteral("clockName")).trimmed(),
							child->attributeValue(QStringLiteral("objectType")).trimmed(),
							child->attributeValue(QStringLiteral("objectInstanceHier")).trimmed()));
					}

					return pins;
				}

				//-----
				// Function: Local::IsSdcList()
				// Date: 11.12.2026
				// True for the five SDC list elements. clockPin is not a list.
				//-----
				bool IsSdcList(AL_IPXACTModels::GenericVendorExtension const* node)
				{
					for (QString const& listName : ListOrder)
					{
						if (IsNamed(node, listName))
						{
							return true;
						}
					}

					return false;
				}

				//-----
				// Function: Local::EnsureClockPin()
				// Changed: 14.12.2026 — Reuse the pin with the same clockName. Do not write id.
				// Date: 11.12.2026
				// Writes one awm:clockPin before the SDC lists. The same clockName keeps that pin.
				//-----
				bool EnsureClockPin(
					AL_IPXACTModels::GenericVendorExtension* sdc,
					QSharedPointer<XmlPin::ClockPin> const& clockPin,
					QString const& objectInstanceHier)
				{
					if (sdc == nullptr || clockPin.isNull() || clockPin->GetClockName().trimmed().isEmpty())
					{
						return false;
					}

					QString const clockName = clockPin->GetClockName().trimmed();
					AL_IPXACTModels::GenericVendorExtension* node = nullptr;
					AL_IPXACTModels::GenericVendorExtension* byPath = nullptr;
					for (AL_IPXACTModels::GenericVendorExtension* child : sdc->getChildExtensions())
					{
						if (!IsNamed(child, QStringLiteral("clockPin")))
						{
							continue;
						}

						// Changed: 14.12.2026 — clockName is unique. The same path is the fallback when the name is new.
						if (child->attributeValue(QStringLiteral("clockName")).trimmed() == clockName)
						{
							node = child;
							break;
						}

						if (byPath == nullptr
							&& child->attributeValue(QStringLiteral("objectInstanceHier")).trimmed() == objectInstanceHier)
						{
							byPath = child;
						}
					}

					if (node == nullptr)
					{
						node = byPath;
					}

					bool changed = false;
					if (node == nullptr)
					{
						node = MakeAwmNode(QStringLiteral("clockPin"), sdc);
						int insertAt = sdc->getChildExtensions().size();
						int index = 0;
						for (AL_IPXACTModels::GenericVendorExtension* child : sdc->getChildExtensions())
						{
							if (IsSdcList(child))
							{
								insertAt = index;
								break;
							}

							++index;
						}

						sdc->getChildExtensions().insert(insertAt, node);
						changed = true;
					}

					clockPin->SetObjectInstanceHier(objectInstanceHier);
					changed = SetAttribute(node, QStringLiteral("clockName"), clockPin->GetClockName()) || changed;
					changed = SetAttribute(node, QStringLiteral("objectType"), clockPin->GetObjectType()) || changed;
					changed = SetAttribute(node, QStringLiteral("objectInstanceHier"), objectInstanceHier) || changed;
					return changed;
				}

				// Changed: 11.12.2026 — Declare before PinTextOf. The definition stays with the TOP SDC helpers.
				QString AttributeText(AL_IPXACTModels::GenericVendorExtension const* item, QString const& name);

				//! Clock name, object type, and path resolved from pinRef or legacy item attributes. Added: 11.12.2026
				struct PinText
				{
					QString ClockName;
					QString ObjectType;
					QString ObjectInstanceHier;
				};

				//-----
				// Function: Local::PinTextOf()
				// Date: 11.12.2026
				// Expands pinRef against this design's clock pins. Missing pinRef uses the item attributes.
				//-----
				PinText PinTextOf(
					XmlPin::ClockPins const& pins,
					AL_IPXACTModels::GenericVendorExtension const* item)
				{
					PinText text;
					// Changed: 14.12.2026 — pinRef stores clockName.
					QSharedPointer<XmlPin::ClockPin> const clockPin = pins.FindByClockName(AttributeText(item, QStringLiteral("pinRef")));
					if (!clockPin.isNull())
					{
						text.ClockName = clockPin->GetClockName().trimmed();
						text.ObjectType = clockPin->GetObjectType().trimmed();
						text.ObjectInstanceHier = clockPin->GetObjectInstanceHier().trimmed();
					}
					else
					{
						text.ClockName = AttributeText(item, QStringLiteral("clockName"));
						text.ObjectType = AttributeText(item, QStringLiteral("objectType"));
						text.ObjectInstanceHier = AttributeText(item, QStringLiteral("objectInstanceHier"));
					}

					// Changed: 14.12.2026 — An empty objectType is get_ports for a top port and get_pins for a hierarchical path.
					if (text.ObjectType.isEmpty() && !text.ObjectInstanceHier.isEmpty())
					{
						if (text.ObjectInstanceHier.contains(QLatin1Char('/')))
						{
							text.ObjectType = QStringLiteral("get_pins");
						}
						else
						{
							text.ObjectType = QStringLiteral("get_ports");
						}
					}

					return text;
				}

				//! One CLK_IN_INFO row in document order. Added: 10.12.2026
				struct ClkInRow
				{
					QString ClockName;
					QString ObjectType;
					QString ObjectInstanceHier;
					QString FreqMHz;
				};

				//! One CMU source row: clock name, object type, hierarchy. Added: 11.12.2026
				struct SourceRow
				{
					QString ClockName;
					QString ObjectType;
					QString ObjectInstanceHier;
				};

				//! One CMU_DIV_INFO row. SourceIdx is the stored index, including 0. Added: 11.12.2026
				struct DividerRow
				{
					QString SourceIdx;
					QString ClockName;
					QString ObjectInstanceHier;
					QString Divide;
				};

				// Changed: 11.12.2026 — Keep the design and component instance so sourceIdx can be traced.
				//! One CMU_OUT_INFO row. SourceIdx is the stored index, including 0. Added: 11.12.2026
				struct OutputRow
				{
					QString SourceIdx;
					QString ClockName;
					QString ObjectInstanceHier;
					//! IP_INST_LIST IP_CLK_KEY. Empty means use ClockName. Added: 16.12.2026
					QString IpClkKey;
					//! Design that stores this row. Added: 11.12.2026
					QSharedPointer<AL_IPXACTModels::Design const> Design;
					//! Chip instance path down to this design. Added: 11.12.2026
					QString InstanceHier;
					//! componentRef of the output pin instance. Added: 11.12.2026
					QString InstanceName;
				};

				//! One IP clock bound to a generated CMU_OUT name. Added: 12.12.2026
				struct IpClockPair
				{
					QString Key;
					QString TopName;
				};

				//! One IP_INST_LIST row. Added: 12.12.2026
				struct IpInstRow
				{
					QString Id;
					QString SdcFile;
					QString Hier;
					QVector<IpClockPair> Clocks;
				};

				//! Design above the one currently being walked. Added: 12.12.2026
				struct HierFrame
				{
					QSharedPointer<AL_IPXACTModels::Design const> Design;
					QString InstanceHier;
					QSharedPointer<AL_IPXACTModels::Component const> DesignOwner;
				};

				//! One IO_INFO row. Added: 12.12.2026
				struct IoRow
				{
					QString Direction;
					QString Port;
					QString BaseClock;
					//! Stored min delay in ns. Added: 14.12.2026
					QString MinDelay;
					//! Stored max delay in ns. Added: 14.12.2026
					QString MaxDelay;
					//! Stored extra SDC options. Added: 14.12.2026
					QString ExtraOpt;
				};

				//! Five SDC tables collected in document order. Added: 11.12.2026
				struct TopSdcTables
				{
					QVector<ClkInRow> ClkIn;
					QVector<SourceRow> CmuDivSrc;
					QVector<DividerRow> CmuDiv;
					QVector<SourceRow> CmuOutSrc;
					QVector<OutputRow> CmuOut;
					//! Instantiation SDC rows. Added: 12.12.2026
					QVector<IpInstRow> IpInst;
					//! Boundary IO rows. Added: 12.12.2026
					QVector<IoRow> IoInfo;
					//! User-marked RST_SYNC_FF_OBJ paths. Added: 12.12.2026
					QStringList RstSync;
					//! One IDEAL_NET_OBJ row. Added: 12.12.2026
					struct IdealNetRow
					{
						QString ObjectType;
						QString ObjectInstanceHier;
					};
					//! User-marked IDEAL_NET_OBJ rows. Added: 12.12.2026
					QVector<IdealNetRow> IdealNet;
				};

				//-----
				// Function: Local::SetError()
				// Date: 10.12.2026
				// Writes failure text when the caller asked for it.
				//-----
				void SetError(QString* errorMessage, QString const& text)
				{
					if (errorMessage != nullptr)
					{
						*errorMessage = text;
					}
				}

				//-----
				// Function: Local::ModelOf()
				// Date: 10.12.2026
				// Read a document from the design cache, then the project library.
				// getDesign() is not used because a miss opens an error dialog.
				//-----
				QSharedPointer<AL_IPXACTModels::Document const> ModelOf(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					VLNV const& vlnv)
				{
					if (!vlnv.isValid())
					{
						return QSharedPointer<AL_IPXACTModels::Document const>();
					}

					if (!designHandler.isNull() && designHandler->containsInDesignCache(vlnv))
					{
						return designHandler->getModelReadOnly(vlnv);
					}

					if (!projectLibraryHandler.isNull() && projectLibraryHandler->contains(vlnv))
					{
						return projectLibraryHandler->getModel(vlnv);
					}

					return QSharedPointer<AL_IPXACTModels::Document const>();
				}

				//-----
				// Function: Local::DesignOf()
				// Date: 10.12.2026
				// Resolve a view hierRef that is a design or a design configuration.
				//-----
				QSharedPointer<AL_IPXACTModels::Design const> DesignOf(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					VLNV const& hierRef)
				{
					QSharedPointer<AL_IPXACTModels::Document const> document =
						ModelOf(designHandler, projectLibraryHandler, hierRef);
					QSharedPointer<AL_IPXACTModels::DesignConfiguration const> configuration =
						document.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
					if (!configuration.isNull())
					{
						return ModelOf(designHandler, projectLibraryHandler, configuration->getDesignRef())
							.dynamicCast<AL_IPXACTModels::Design const>();
					}

					return document.dynamicCast<AL_IPXACTModels::Design const>();
				}

				//-----
				// Function: Local::CachedDesign()
				// Date: 14.12.2026
				// Returns the cached design model. getModel() clones, so writes use this object.
				//-----
				QSharedPointer<AL_IPXACTModels::Design> CachedDesign(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					VLNV const& vlnv)
				{
					if (designHandler.isNull() || !vlnv.isValid())
					{
						return QSharedPointer<AL_IPXACTModels::Design>();
					}

					QSharedPointer<AL_IPXACTModels::Design const> const cached =
						designHandler->getModelReadOnly(vlnv).dynamicCast<AL_IPXACTModels::Design const>();
					return cached.constCast<AL_IPXACTModels::Design>();
				}

				//-----
				// Function: Local::LoadCachedDesigns()
				// Date: 14.12.2026
				// Loads every design document currently in the design handler cache.
				//-----
				QVector<QSharedPointer<AL_IPXACTModels::Design>> LoadCachedDesigns(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler)
				{
					QVector<QSharedPointer<AL_IPXACTModels::Design>> designs;
					if (designHandler.isNull())
					{
						return designs;
					}

					for (VLNV const& vlnv : designHandler->getAllVLNVs())
					{
						if (designHandler->getDocumentType(vlnv) != VLNV::DESIGN)
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::Design> const design = CachedDesign(designHandler, vlnv);
						if (!design.isNull())
						{
							designs.append(design);
						}
					}

					return designs;
				}

				//-----
				// Function: Local::ChildDesignOfInstance()
				// Date: 14.12.2026
				// Resolves the hierarchical design of one component instance.
				//-----
				QSharedPointer<AL_IPXACTModels::Design const> ChildDesignOfInstance(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance)
				{
					if (designHandler.isNull() || instance.isNull() || instance->getComponentRef().isNull())
					{
						return QSharedPointer<AL_IPXACTModels::Design const>();
					}

					QSharedPointer<AL_IPXACTModels::Component const> const component =
						designHandler->getModelReadOnly(*instance->getComponentRef())
							.dynamicCast<AL_IPXACTModels::Component const>();
					if (component.isNull())
					{
						return QSharedPointer<AL_IPXACTModels::Design const>();
					}

					QStringList const hierViews = component->getHierViews();
					if (hierViews.isEmpty())
					{
						return QSharedPointer<AL_IPXACTModels::Design const>();
					}

					QSharedPointer<AL_IPXACTModels::Document const> const document =
						designHandler->getModelReadOnly(component->getHierRef(hierViews.first()));
					QSharedPointer<AL_IPXACTModels::DesignConfiguration const> const configuration =
						document.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
					if (!configuration.isNull())
					{
						return designHandler->getModelReadOnly(configuration->getDesignRef())
							.dynamicCast<AL_IPXACTModels::Design const>();
					}

					return document.dynamicCast<AL_IPXACTModels::Design const>();
				}

				//-----
				// Function: Local::CollectPathsToDesign()
				// Date: 14.12.2026
				// Collects instance paths from one design down to the target design VLNV.
				//-----
				void CollectPathsToDesign(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					VLNV const& targetVlnv,
					QString const& path,
					QStringList& paths,
					QSet<QString>& visiting)
				{
					if (design.isNull())
					{
						return;
					}

					if (design->getVlnv() == targetVlnv)
					{
						paths.append(path);
						return;
					}

					QString const designKey = design->getVlnv().toString();
					if (visiting.contains(designKey) || design->getComponentInstances().isNull())
					{
						return;
					}

					visiting.insert(designKey);
					for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance :
						*design->getComponentInstances())
					{
						QSharedPointer<AL_IPXACTModels::Design const> const child =
							ChildDesignOfInstance(designHandler, instance);
						if (child.isNull() || instance.isNull())
						{
							continue;
						}

						QString const childPath = path.isEmpty()
							? instance->getInstanceName()
							: path + QLatin1Char('/') + instance->getInstanceName();
						CollectPathsToDesign(designHandler, child, targetVlnv, childPath, paths, visiting);
					}
					visiting.remove(designKey);
				}

				//-----
				// Function: Local::DesignContains()
				// Date: 14.12.2026
				// True when candidate is the clicked design or its hierarchy contains that design.
				//-----
				bool DesignContains(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& candidate,
					QSharedPointer<AL_IPXACTModels::Design const> const& clicked)
				{
					if (candidate.isNull() || clicked.isNull())
					{
						return false;
					}

					if (candidate.data() == clicked.data() || candidate->getVlnv() == clicked->getVlnv())
					{
						return true;
					}

					QStringList paths;
					QSet<QString> visiting;
					CollectPathsToDesign(
						designHandler, candidate, clicked->getVlnv(), QString(), paths, visiting);
					return !paths.isEmpty();
				}

				//-----
				// Function: Local::DesignIsInstantiated()
				// Date: 14.12.2026
				// True when another cached design instantiates this design.
				//-----
				bool DesignIsInstantiated(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QVector<QSharedPointer<AL_IPXACTModels::Design>> const& designs,
					QSharedPointer<AL_IPXACTModels::Design const> const& candidate)
				{
					if (candidate.isNull())
					{
						return false;
					}

					for (QSharedPointer<AL_IPXACTModels::Design> const& design : designs)
					{
						if (design.isNull()
							|| design->getVlnv() == candidate->getVlnv()
							|| design->getComponentInstances().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance :
							*design->getComponentInstances())
						{
							QSharedPointer<AL_IPXACTModels::Design const> const child =
								ChildDesignOfInstance(designHandler, instance);
							if (!child.isNull() && child->getVlnv() == candidate->getVlnv())
							{
								return true;
							}
						}
					}

					return false;
				}

				//-----
				// Function: Local::FindSdcDesign()
				// Date: 14.12.2026
				// Finds the TOP design that stores awm:sdc for the clicked design.
				//-----
				QSharedPointer<AL_IPXACTModels::Design> FindSdcDesign(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_IPXACTModels::Design> const& clicked)
				{
					if (clicked.isNull())
					{
						return clicked;
					}

					if (!FindSdc(clicked).isNull())
					{
						return clicked;
					}

					QVector<QSharedPointer<AL_IPXACTModels::Design>> const designs = LoadCachedDesigns(designHandler);
					QSharedPointer<AL_IPXACTModels::Design> onlySdc;
					int sdcCount = 0;
					for (QSharedPointer<AL_IPXACTModels::Design> const& design : designs)
					{
						if (design.isNull() || FindSdc(design).isNull())
						{
							continue;
						}

						++sdcCount;
						onlySdc = design;
						if (DesignContains(designHandler, design, clicked))
						{
							if (design->getVlnv() == clicked->getVlnv())
							{
								return clicked;
							}

							return design;
						}
					}

					if (sdcCount == 1 && !onlySdc.isNull())
					{
						return onlySdc;
					}

					for (QSharedPointer<AL_IPXACTModels::Design> const& design : designs)
					{
						if (design.isNull() || DesignIsInstantiated(designHandler, designs, design))
						{
							continue;
						}

						if (design->getVlnv() == clicked->getVlnv())
						{
							return clicked;
						}

						if (DesignContains(designHandler, design, clicked))
						{
							return design;
						}
					}

					return clicked;
				}

				//-----
				// Function: Local::StoredPhysicalPorts()
				// Date: 14.12.2026
				// Collects stored physicalPort values from every SDC list.
				//-----
				QStringList StoredPhysicalPorts(AL_IPXACTModels::GenericVendorExtension* sdc)
				{
					QStringList ports;
					if (sdc == nullptr)
					{
						return ports;
					}

					for (AL_IPXACTModels::GenericVendorExtension* list : sdc->getChildExtensions())
					{
						if (list == nullptr)
						{
							continue;
						}

						for (AL_IPXACTModels::GenericVendorExtension* child : list->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							QString const port = child->attributeValue(QStringLiteral("physicalPort")).trimmed();
							if (!port.isEmpty())
							{
								ports.append(port);
							}
						}
					}

					return ports;
				}

				//-----
				// Function: Local::PrefixFromStoredPath()
				// Date: 14.12.2026
				// Recovers the parent instance path from a stored root physicalPort.
				//-----
				QString PrefixFromStoredPath(
					AL_IPXACTModels::GenericVendorExtension* sdc,
					AL_IPXACTModels::ComponentInstance* componentInstance,
					QString const& logicalPort,
					QString const& localPhysicalPort)
				{
					if (sdc == nullptr || localPhysicalPort.isEmpty())
					{
						return QString();
					}

					QString const componentRef = ComponentRef(componentInstance);
					QString const suffix = componentInstance == nullptr
						? QLatin1Char('/') + localPhysicalPort
						: QLatin1Char('/') + componentInstance->getInstanceName() + QLatin1Char('/') + localPhysicalPort;

					for (AL_IPXACTModels::GenericVendorExtension* list : sdc->getChildExtensions())
					{
						if (list == nullptr)
						{
							continue;
						}

						for (AL_IPXACTModels::GenericVendorExtension* child : list->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							if (child->attributeValue(QStringLiteral("componentRef")) != componentRef
								|| child->attributeValue(QStringLiteral("logicalPort")) != logicalPort)
							{
								continue;
							}

							QString const stored = child->attributeValue(QStringLiteral("physicalPort")).trimmed();
							if (stored.endsWith(suffix))
							{
								return stored.left(stored.size() - suffix.size());
							}
						}
					}

					return QString();
				}

				//-----
				// Function: Local::RootPhysicalPort()
				// Date: 14.12.2026
				// Builds the TOP-root physicalPort for one clicked port map.
				//-----
				QString RootPhysicalPort(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_IPXACTModels::Design> const& clicked,
					QSharedPointer<AL_IPXACTModels::Design> const& top,
					AL_IPXACTModels::ComponentInstance* componentInstance,
					QString const& logicalPort,
					QString const& localPhysicalPort)
				{
					if (clicked.isNull() || top.isNull() || localPhysicalPort.isEmpty())
					{
						return QString();
					}

					bool const clickedIsTop = clicked.data() == top.data()
						|| clicked->getVlnv() == top->getVlnv();
					QString prefix;
					if (!clickedIsTop)
					{
						QStringList paths;
						QSet<QString> visiting;
						CollectPathsToDesign(
							designHandler, top, clicked->getVlnv(), QString(), paths, visiting);
						if (paths.size() == 1)
						{
							prefix = paths.first();
						}
						else if (paths.size() > 1)
						{
							QStringList const stored = StoredPhysicalPorts(FindSdc(top).data());
							prefix = paths.first();
							for (QString const& path : paths)
							{
								bool matched = false;
								for (QString const& port : stored)
								{
									if (port.startsWith(path + QLatin1Char('/'))
										&& port.endsWith(localPhysicalPort))
									{
										prefix = path;
										matched = true;
										break;
									}
								}

								if (matched)
								{
									break;
								}
							}
						}
						else
						{
							prefix = PrefixFromStoredPath(
								FindSdc(top).data(), componentInstance, logicalPort, localPhysicalPort);
						}
					}

					if (componentInstance != nullptr)
					{
						QString const local = componentInstance->getInstanceName()
							+ QLatin1Char('/') + localPhysicalPort;
						if (prefix.isEmpty())
						{
							return local;
						}

						return prefix + QLatin1Char('/') + local;
					}

					if (clickedIsTop || prefix.isEmpty())
					{
						return localPhysicalPort;
					}

					return prefix + QLatin1Char('/') + localPhysicalPort;
				}

				//-----
				// Function: Local::AttributeText()
				// Date: 11.12.2026
				// Trimmed attribute text. An absent attribute is empty.
				//-----
				QString AttributeText(AL_IPXACTModels::GenericVendorExtension const* item, QString const& name)
				{
					if (item == nullptr)
					{
						return QString();
					}

					return item->attributeValue(name).trimmed();
				}

				//-----
				// Function: Local::SingleBitRangeStripped()
				// Date: 11.12.2026
				// Drop [n..n]. A one-bit range is the plain pin name. A wider range stays.
				//-----
				QString SingleBitRangeStripped(QString const& hier)
				{
					static QRegularExpression const range(QStringLiteral(R"(\[(\d+)\.\.\1\])"));
					QString stripped = hier;
					stripped.remove(range);
					return stripped;
				}

				//-----
				// Function: Local::PrefixedHier()
				// Changed: 11.12.2026 — Drop a one-bit [n..n] range from the stored pin path.
				// Date: 11.12.2026
				// Prepend the chip instance path. An empty prefix keeps the stored path.
				//-----
				QString PrefixedHier(QString const& instanceHier, QString const& storedHier)
				{
					// Changed: 11.12.2026 — [0..0] is one bit, so the generated path keeps the pin name only.
					QString const stored = SingleBitRangeStripped(storedHier);
					if (instanceHier.isEmpty())
					{
						return stored;
					}

					return instanceHier + QLatin1Char('/') + stored;
				}

				//-----
				// Function: Local::AppendStoredRows()
				// Changed: 14.12.2026 — Keep the stored CMU_OUT sourceIdx. Empty objectType is filled from the pin path.
				// Changed: 11.12.2026 — Store design, instance path, and componentRef on CMU_OUT rows.
				// Changed: 11.12.2026 — Prefix objectInstanceHier with the chip instance path.
				// Changed: 11.12.2026 — Expand pinRef to clock name, object type, and path. Legacy item attributes remain a fallback.
				// Changed: 11.12.2026 — Replaces AppendClkIn. Copies all five awm lists in document order.
				// Date: 10.12.2026
				// Copy stored CLK_IN_INFO items in child order. An empty column is skipped.
				//-----
				void AppendStoredRows(
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& instanceHier,
					TopSdcTables& tables)
				{
					if (design.isNull())
					{
						return;
					}

					AL_IPXACTModels::GenericVendorExtension* const sdc = FindSdc(design).data();
					XmlPin::ClockPins const pins = LoadClockPins(sdc);

					AL_IPXACTModels::GenericVendorExtension* const clkInList =
						FindList(sdc, QStringLiteral("CLK_IN_INFO"));
					if (clkInList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : clkInList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							PinText const pin = PinTextOf(pins, child);
							ClkInRow row;
							row.ClockName = pin.ClockName;
							row.ObjectType = pin.ObjectType;
							row.ObjectInstanceHier = PrefixedHier(instanceHier, pin.ObjectInstanceHier);
							row.FreqMHz = AttributeText(child, QStringLiteral("freqMHz"));
							if (row.ClockName.isEmpty()
								|| row.ObjectType.isEmpty()
								|| row.ObjectInstanceHier.isEmpty()
								|| row.FreqMHz.isEmpty())
							{
								continue;
							}

							tables.ClkIn.append(row);
						}
					}

					AL_IPXACTModels::GenericVendorExtension* const divSrcList =
						FindList(sdc, QStringLiteral("CMU_DIV_SRC_INFO"));
					if (divSrcList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : divSrcList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							PinText const pin = PinTextOf(pins, child);
							SourceRow row;
							row.ClockName = pin.ClockName;
							row.ObjectType = pin.ObjectType;
							row.ObjectInstanceHier = PrefixedHier(instanceHier, pin.ObjectInstanceHier);
							if (row.ClockName.isEmpty() || row.ObjectType.isEmpty() || row.ObjectInstanceHier.isEmpty())
							{
								continue;
							}

							tables.CmuDivSrc.append(row);
						}
					}

					AL_IPXACTModels::GenericVendorExtension* const divList =
						FindList(sdc, QStringLiteral("CMU_DIV_INFO"));
					if (divList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : divList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							PinText const pin = PinTextOf(pins, child);
							DividerRow row;
							row.SourceIdx = AttributeText(child, QStringLiteral("sourceIdx"));
							row.ClockName = pin.ClockName;
							row.ObjectInstanceHier = PrefixedHier(instanceHier, pin.ObjectInstanceHier);
							row.Divide = AttributeText(child, QStringLiteral("divide"));
							if (row.SourceIdx.isEmpty()
								|| row.ClockName.isEmpty()
								|| row.ObjectInstanceHier.isEmpty()
								|| row.Divide.isEmpty())
							{
								continue;
							}

							tables.CmuDiv.append(row);
						}
					}

					AL_IPXACTModels::GenericVendorExtension* const outSrcList =
						FindList(sdc, QStringLiteral("CMU_OUT_SRC_INFO"));
					if (outSrcList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : outSrcList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							PinText const pin = PinTextOf(pins, child);
							SourceRow row;
							row.ClockName = pin.ClockName;
							row.ObjectType = pin.ObjectType;
							row.ObjectInstanceHier = PrefixedHier(instanceHier, pin.ObjectInstanceHier);
							if (row.ClockName.isEmpty() || row.ObjectType.isEmpty() || row.ObjectInstanceHier.isEmpty())
							{
								continue;
							}

							tables.CmuOutSrc.append(row);
						}
					}

					AL_IPXACTModels::GenericVendorExtension* const outList =
						FindList(sdc, QStringLiteral("CMU_OUT_INFO"));
					if (outList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : outList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							PinText const pin = PinTextOf(pins, child);
							OutputRow row;
							row.SourceIdx = AttributeText(child, QStringLiteral("sourceIdx"));
							row.ClockName = pin.ClockName;
							row.ObjectInstanceHier = PrefixedHier(instanceHier, pin.ObjectInstanceHier);
							// Changed: 16.12.2026 — Keep ipClkKey so IP_INST_LIST uses the stored clock key.
							row.IpClkKey = AttributeText(child, QStringLiteral("ipClkKey"));
							// Changed: 11.12.2026 — Keep the design and component instance for source index tracing.
							row.Design = design;
							row.InstanceHier = instanceHier;
							row.InstanceName = AttributeText(child, QStringLiteral("componentRef"));
							if (row.SourceIdx.isEmpty() || row.ClockName.isEmpty() || row.ObjectInstanceHier.isEmpty())
							{
								continue;
							}

							tables.CmuOut.append(row);
						}
					}
				}

				//-----
				// Function: Local::CollectClkIn()
				// Changed: 11.12.2026 — Carry the component-instance path and pass it to AppendStoredRows.
				// Changed: 11.12.2026 — Fill all five tables. A seen design VLNV skips every list.
				// Date: 10.12.2026
				// Depth-first. Parent items come before instance designs. Seen design VLNVs are skipped.
				//-----
				void CollectClkIn(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& instanceHier,
					QSet<QString>& seenDesigns,
					TopSdcTables& tables)
				{
					if (design.isNull())
					{
						return;
					}

					QString const designKey = design->getVlnv().toString();
					if (seenDesigns.contains(designKey))
					{
						return;
					}
					seenDesigns.insert(designKey);
					AppendStoredRows(design, instanceHier, tables);

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> instances =
						design->getComponentInstances();
					if (instances.isNull())
					{
						return;
					}

					for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance : *instances)
					{
						if (instance.isNull() || instance->getComponentRef().isNull())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::Component const> child =
							ModelOf(designHandler, projectLibraryHandler, *instance->getComponentRef())
								.dynamicCast<AL_IPXACTModels::Component const>();
						if (child.isNull())
						{
							continue;
						}

						QStringList const hierViews = child->getHierViews();
						if (hierViews.isEmpty())
						{
							continue;
						}

						// Changed: 11.12.2026 — Extend the chip instance path with this component instance name.
						QString const childHier = instanceHier.isEmpty()
							? instance->getInstanceName()
							: instanceHier + QLatin1Char('/') + instance->getInstanceName();
						CollectClkIn(
							designHandler,
							projectLibraryHandler,
							DesignOf(designHandler, projectLibraryHandler, child->getHierRef(hierViews.first())),
							childHier,
							seenDesigns,
							tables);
					}
				}

				//-----
				// Function: Local::ComponentOfInstance()
				// Date: 11.12.2026
				// Load the component referenced by one component instance in this design.
				//-----
				QSharedPointer<AL_IPXACTModels::Component const> ComponentOfInstance(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& instanceName)
				{
					if (design.isNull() || design->getComponentInstances().isNull() || instanceName.isEmpty())
					{
						return QSharedPointer<AL_IPXACTModels::Component const>();
					}

					for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance :
						*design->getComponentInstances())
					{
						if (instance.isNull() || instance->getInstanceName() != instanceName)
						{
							continue;
						}

						if (instance->getComponentRef().isNull())
						{
							return QSharedPointer<AL_IPXACTModels::Component const>();
						}

						return ModelOf(designHandler, projectLibraryHandler, *instance->getComponentRef())
							.dynamicCast<AL_IPXACTModels::Component const>();
					}

					return QSharedPointer<AL_IPXACTModels::Component const>();
				}

				//-----
				// Function: Local::BusNamed()
				// Date: 11.12.2026
				// Find one bus interface by name. A missing bus is null.
				//-----
				QSharedPointer<AL_IPXACTModels::BusInterface> BusNamed(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& busName)
				{
					if (component.isNull() || component->getBusInterfaces().isNull())
					{
						return QSharedPointer<AL_IPXACTModels::BusInterface>();
					}

					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
					{
						if (!bus.isNull() && bus->name() == busName)
						{
							return bus;
						}
					}

					return QSharedPointer<AL_IPXACTModels::BusInterface>();
				}

				//-----
				// Function: Local::BusHasPhysicalDirection()
				// Date: 11.12.2026
				// True when a mapped physical port has this direction.
				// requireLogicalClk limits the check to the port map whose logical port is clk.
				//-----
				bool BusHasPhysicalDirection(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QSharedPointer<AL_IPXACTModels::BusInterface> const& bus,
					AL_IPXACTModels::DirectionTypes::Direction direction,
					bool requireLogicalClk)
				{
					if (component.isNull() || bus.isNull() || bus->getAbstractionTypes().isNull())
					{
						return false;
					}

					for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
						*bus->getAbstractionTypes())
					{
						if (abstraction.isNull() || abstraction->getPortMaps().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
						{
							if (portMap.isNull()
								|| portMap->getLogicalPort().isNull()
								|| portMap->getPhysicalPort().isNull())
							{
								continue;
							}

							if (requireLogicalClk
								&& portMap->getLogicalPort()->name_ != QStringLiteral("clk"))
							{
								continue;
							}

							QSharedPointer<AL_IPXACTModels::Port> const port =
								component->getPort(portMap->getPhysicalPort()->name_);
							if (!port.isNull() && port->getDirection() == direction)
							{
								return true;
							}
						}
					}

					return false;
				}

				//-----
				// Function: Local::ClockInBusNames()
				// Date: 11.12.2026
				// Bus interfaces whose logical clk physical port direction is in.
				// An enable input such as i_en is not included.
				//-----
				QStringList ClockInBusNames(QSharedPointer<AL_IPXACTModels::Component const> const& component)
				{
					QStringList names;
					if (component.isNull() || component->getBusInterfaces().isNull())
					{
						return names;
					}

					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
					{
						if (bus.isNull())
						{
							continue;
						}

						if (BusHasPhysicalDirection(
							component,
							bus,
							AL_IPXACTModels::DirectionTypes::IN,
							true))
						{
							names.append(bus->name());
						}
					}

					return names;
				}

				//-----
				// Function: Local::SourceIndexOf()
				// Date: 11.12.2026
				// Index of a generated CMU_OUT_SRC path, or -1 when it is not in the list.
				//-----
				int SourceIndexOf(QVector<SourceRow> const& sources, QString const& path)
				{
					for (int index = 0; index < sources.size(); ++index)
					{
						if (sources.at(index).ObjectInstanceHier == path)
						{
							return index;
						}
					}

					return -1;
				}

				//-----
				// Function: Local::TraceCmuOutSource()
				// Date: 11.12.2026
				// Follow logical clk inputs to an output driver in this design.
				// A visited component instance is not opened again. Returns the smallest source index, or -1.
				//-----
				int TraceCmuOutSource(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QVector<SourceRow> const& sources,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& instanceHier,
					QString const& instanceName,
					QSet<QString>& visited)
				{
					if (design.isNull() || instanceName.isEmpty())
					{
						return -1;
					}

					QString const instancePath = PrefixedHier(instanceHier, instanceName);
					if (visited.contains(instancePath))
					{
						return -1;
					}

					visited.insert(instancePath);
					QSharedPointer<AL_IPXACTModels::Component const> const component = ComponentOfInstance(
						designHandler,
						projectLibraryHandler,
						design,
						instanceName);
					QStringList const inBuses = ClockInBusNames(component);
					if (inBuses.isEmpty() || design->getInterconnections().isNull())
					{
						return -1;
					}

					int best = -1;
					for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
						*design->getInterconnections())
					{
						if (interconnection.isNull() || interconnection->getActiveInterfaces().isNull())
						{
							continue;
						}

						bool touchesInBus = false;
						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active :
							*interconnection->getActiveInterfaces())
						{
							if (!active.isNull()
								&& active->getComponentReference() == instanceName
								&& inBuses.contains(active->getBusReference()))
							{
								touchesInBus = true;
								break;
							}
						}

						if (!touchesInBus)
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& driver :
							*interconnection->getActiveInterfaces())
						{
							if (driver.isNull())
							{
								continue;
							}

							if (driver->getComponentReference() == instanceName
								&& inBuses.contains(driver->getBusReference()))
							{
								continue;
							}

							QSharedPointer<AL_IPXACTModels::Component const> const driverComponent =
								ComponentOfInstance(
									designHandler,
									projectLibraryHandler,
									design,
									driver->getComponentReference());
							QSharedPointer<AL_IPXACTModels::BusInterface> const driverBus = BusNamed(
								driverComponent,
								driver->getBusReference());
							if (!BusHasPhysicalDirection(
								driverComponent,
								driverBus,
								AL_IPXACTModels::DirectionTypes::OUT,
								false))
							{
								continue;
							}

							QString const driverPath = PrefixedHier(
								instanceHier,
								driver->getComponentReference() + QLatin1Char('/') + driver->getBusReference());
							int const direct = SourceIndexOf(sources, driverPath);
							if (direct >= 0)
							{
								if (best < 0 || direct < best)
								{
									best = direct;
								}

								continue;
							}

							int const nested = TraceCmuOutSource(
								designHandler,
								projectLibraryHandler,
								sources,
								design,
								instanceHier,
								driver->getComponentReference(),
								visited);
							if (nested >= 0 && (best < 0 || nested < best))
							{
								best = nested;
							}
						}
					}

					return best;
				}

				//-----
				// Function: Local::AssignCmuOutSourceIndexes()
				// Date: 11.12.2026
				// Overwrite CMU_OUT sourceIdx when the input clock reaches a CMU_OUT_SRC pin.
				// A miss keeps the stored index. Hier interfaces are not followed.
				//-----
				void AssignCmuOutSourceIndexes(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					TopSdcTables& tables)
				{
					for (OutputRow& row : tables.CmuOut)
					{
						QSet<QString> visited;
						int const found = TraceCmuOutSource(
							designHandler,
							projectLibraryHandler,
							tables.CmuOutSrc,
							row.Design,
							row.InstanceHier,
							row.InstanceName,
							visited);
						if (found < 0)
						{
							continue;
						}

						row.SourceIdx = QString::number(found);
					}
				}

				//-----
				// Function: Local::TclQuote()
				// Date: 10.12.2026
				// Quote a Tcl word and escape backslash and double quote.
				//-----
				QString TclQuote(QString const& text)
				{
					QString escaped = text;
					escaped.replace(QLatin1Char('\\'), QStringLiteral("\\\\"));
					escaped.replace(QLatin1Char('"'), QStringLiteral("\\\""));
					return QLatin1Char('"') + escaped + QLatin1Char('"');
				}

				//-----
				// Function: Local::TclNumber()
				// Date: 10.12.2026
				// Keep a numeric freqMHz bare. Anything else is quoted.
				//-----
				QString TclNumber(QString const& text)
				{
					bool ok = false;
					text.toDouble(&ok);
					if (ok)
					{
						return text;
					}

					return TclQuote(text);
				}

				//-----
				// Function: Local::AppendSet()
				// Date: 11.12.2026
				// Writes one set block. countName empty omits the llength line.
				//-----
				void AppendSet(QString& text, QString const& name, QStringList const& rows, QString const& countName)
				{
					text += QStringLiteral("    set %1 {\n").arg(name);
					for (QString const& row : rows)
					{
						text += QStringLiteral("        { %1 }\n").arg(row);
					}
					text += QStringLiteral("    }\n");
					if (!countName.isEmpty())
					{
						text += QStringLiteral("    set %1 [llength $%2]\n").arg(countName, name);
					}
				}

				//-----
				// Function: Local::TclWord()
				// Date: 12.12.2026
				// Leave a plain identifier bare. Quote anything else.
				//-----
				QString TclWord(QString const& text)
				{
					static QRegularExpression const ident(QStringLiteral("^[A-Za-z_][A-Za-z0-9_]*$"));
					if (ident.match(text).hasMatch())
					{
						return text;
					}

					return TclQuote(text);
				}

				//-----
				// Function: Local::SdcHeader()
				// Date: 12.12.2026
				// ROA_TOP_261210.sdc lines 1-22, copied as written.
				//-----
				QString SdcHeader()
				{
					return QStringLiteral(
						"#################################################################\n"
						"## SDC Version Define (ROA_TOP - Canonical Unified Top SDC)\n"
						"#################################################################\n"
						"    set sdc_version 2.1\n"
						"    set_units -time ns -resistance kOhm -capacitance pF -voltage V -current mA\n"
						"\n"
						"    if {[info exists synopsys_program_name] && $synopsys_program_name == \"dc_shell\"} {\n"
						"        set CLK_MARGIN 0.3\n"
						"        set pre_cts    1\n"
						"    } else {\n"
						"        set CLK_MARGIN 0.0\n"
						"        set pre_cts    0\n"
						"    }\n"
						"    set clock_ratio  [expr 1.0 - $CLK_MARGIN]\n"
						"    set clock_margin $CLK_MARGIN\n"
						"\n"
						"    set SDC_TOP \"\"\n"
						"    set REPO_IMPL $env(REPO_IMPL)\n"
						"\n"
						"    set_dont_touch [get_cells -quiet -hier *udnt_*]\n"
						"    set_dont_touch [get_cells -quiet -hier *u_dnt_*]\n"
						"\n");
				}

				//-----
				// Function: Local::SdcFindLeafcellOutput()
				// Date: 15.12.2026
				// ROA_TOP_261215.sdc Find Leafcell output block, copied as written.
				//-----
				QString SdcFindLeafcellOutput()
				{
					return QStringLiteral(
						"#################################################################\n"
						"## Find Leafcell output\n"
						"#################################################################\n"
						"for { set loop_idx 0 } { $loop_idx < $CLK_IN_NUM } { incr loop_idx } {\n"
						"    set var_clk_obj_type    [lindex $CLK_IN_INFO $loop_idx 1]\n"
						"    set var_clk_obj_point   [lindex $CLK_IN_INFO $loop_idx 2]\n"
						"    if { $var_clk_obj_type == \"get_pins\" } {\n"
						"        lset CLK_IN_INFO $loop_idx 2 [find_leaf_cell_outpin $var_clk_obj_point]\n"
						"    }\n"
						"}\n"
						"for { set loop_idx 0 } { $loop_idx < $CMU_DIV_SRC_NUM } { incr loop_idx } {\n"
						"    set var_clk_obj_point   [lindex $CMU_DIV_SRC_INFO $loop_idx 2]\n"
						"    lset CMU_DIV_SRC_INFO $loop_idx 2 [find_leaf_cell_outpin $var_clk_obj_point]\n"
						"}\n"
						"for { set loop_idx 0 } { $loop_idx < $CMU_DIV_NUM } { incr loop_idx } {\n"
						"    set var_clk_obj_point   [lindex $CMU_DIV_INFO $loop_idx 2]\n"
						"    lset CMU_DIV_INFO $loop_idx 2 [find_leaf_cell_outpin $var_clk_obj_point]\n"
						"}\n"
						"for { set loop_idx 0 } { $loop_idx < $CMU_OUT_SRC_NUM } { incr loop_idx } {\n"
						"    set var_clk_obj_point   [lindex $CMU_OUT_SRC_INFO $loop_idx 2]\n"
						"    lset CMU_OUT_SRC_INFO $loop_idx 2 [find_leaf_cell_outpin $var_clk_obj_point]\n"
						"}\n"
						"for { set loop_idx 0 } { $loop_idx < $CMU_OUT_NUM } { incr loop_idx } {\n"
						"    set var_clk_obj_point   [lindex $CMU_OUT_INFO $loop_idx 2]\n"
						"    lset CMU_OUT_INFO $loop_idx 2 [find_leaf_cell_outpin $var_clk_obj_point]\n"
						"}\n"
						"for { set loop_idx 0 } { $loop_idx < $RST_SYNC_FF_NUM } { incr loop_idx } {\n"
						"    set var_clk_obj_point   [lindex $RST_SYNC_FF_OBJ $loop_idx]\n"
						"    puts $var_clk_obj_point\n"
						"    lset RST_SYNC_FF_OBJ $loop_idx [find_leaf_cell_outpin $var_clk_obj_point]\n"
						"    puts [lindex $RST_SYNC_FF_OBJ $loop_idx]\n"
						"}\n"
						"for { set loop_idx 0 } { $loop_idx < $IDEAL_NET_NUM } { incr loop_idx } {\n"
						"    set var_clk_obj_point   [lindex $IDEAL_NET_OBJ $loop_idx 1]\n"
						"    puts $var_clk_obj_point\n"
						"    lset IDEAL_NET_OBJ $loop_idx 1 [find_leaf_cell_outpin $var_clk_obj_point]\n"
						"    puts [lindex $IDEAL_NET_OBJ 1 $loop_idx]\n"
						"}\n"
						"\n");
				}

				//-----
				// Function: Local::SdcCommands()
				// Changed: 16.12.2026 — CASE ANALYSIS writes reset false-path report puts and
				// one asynchronous set_clock_groups built from CLK_IN_INFO clock names.
				// Changed: 15.12.2026 — Find Leafcell before Environment End; [SDC report] puts (ROA_TOP_261215.sdc).
				// Date: 12.12.2026
				// ROA_TOP_261210.sdc lines 234-373, copied as written.
				//-----
				QString SdcCommands()
				{
					return SdcFindLeafcellOutput() + QStringLiteral(
						"#################################################################\n"
						"## SDC Environment End\n"
						"#################################################################\n"
						"\n"
						"\n"
						"#################################################################\n"
						"## Create Clock (Input / Primary Clocks)\n"
						"#################################################################\n"
						"    for { set loop_idx 0 } { $loop_idx < $CLK_IN_NUM } { incr loop_idx } {\n"
						"        set var_clk_name        [lindex $CLK_IN_INFO $loop_idx 0]\n"
						"        set var_clk_obj_type    [lindex $CLK_IN_INFO $loop_idx 1]\n"
						"        set var_clk_obj_point   [lindex $CLK_IN_INFO $loop_idx 2]\n"
						"        set var_clk_freq        [lindex $CLK_IN_INFO $loop_idx 3]\n"
						"        set var_clk_period      [expr 1000.0 / ${var_clk_freq} * ${clock_ratio}]\n"
						"\n"
						"        puts \"\\[SDC report\\] create_clock $var_clk_name $var_clk_obj_point ($var_clk_freq MHz)\"\n"
						"        create_clock    [${var_clk_obj_type} ${SDC_TOP}${var_clk_obj_point}] \\\n"
						"            -name       ${var_clk_name} \\\n"
						"            -period     ${var_clk_period} \\\n"
						"            -waveform   [list 0 [expr ${var_clk_period} / 2.0]] -add\n"
						"        set CMU_CLK_OBJ(${var_clk_name}) ${SDC_TOP}${var_clk_obj_point}\n"
						"    }\n"
						"\n"
						"#################################################################\n"
						"## CMU Block (Dividers & Leaf Clocks)\n"
						"#################################################################\n"
						"    for { set loop_idx 0 } { $loop_idx < $CMU_DIV_NUM } { incr loop_idx } {\n"
						"        set var_src_idx         [lindex $CMU_DIV_INFO $loop_idx 0]\n"
						"        set var_src_name        [lindex $CMU_DIV_SRC_INFO ${var_src_idx} 0]\n"
						"        set var_src_obj_type    [lindex $CMU_DIV_SRC_INFO ${var_src_idx} 1]\n"
						"        set var_src_obj_point   [lindex $CMU_DIV_SRC_INFO ${var_src_idx} 2]\n"
						"\n"
						"        set var_clk_name        [lindex $CMU_DIV_INFO $loop_idx 1]\n"
						"        set var_clk_obj_point   [lindex $CMU_DIV_INFO $loop_idx 2]\n"
						"        set var_clk_div         [lindex $CMU_DIV_INFO $loop_idx 3]\n"
						"\n"
						"        puts \"\\[SDC report\\] create_generated_clock $var_clk_name $var_clk_obj_point -div $var_clk_div\"\n"
						"        create_generated_clock [get_pins ${SDC_TOP}${var_clk_obj_point}] \\\n"
						"            -name           ${var_clk_name} \\\n"
						"            -master_clock   [get_clocks ${var_src_name}] \\\n"
						"            -source         [${var_src_obj_type} ${SDC_TOP}${var_src_obj_point}] \\\n"
						"            -divide_by      ${var_clk_div} \\\n"
						"            -add\n"
						"        set CMU_CLK_OBJ(${var_clk_name}) ${SDC_TOP}${var_clk_obj_point}\n"
						"    }\n"
						"\n"
						"    for { set loop_idx 0 } { $loop_idx < $CMU_OUT_NUM } { incr loop_idx } {\n"
						"        set var_src_idx         [lindex $CMU_OUT_INFO $loop_idx 0]\n"
						"        set var_src_name        [lindex $CMU_OUT_SRC_INFO ${var_src_idx} 0]\n"
						"        set var_src_obj_type    [lindex $CMU_OUT_SRC_INFO ${var_src_idx} 1]\n"
						"        set var_src_obj_point   [lindex $CMU_OUT_SRC_INFO ${var_src_idx} 2]\n"
						"\n"
						"        set var_clk_name        [lindex $CMU_OUT_INFO $loop_idx 1]\n"
						"        set var_clk_obj_point   [lindex $CMU_OUT_INFO $loop_idx 2]\n"
						"        puts \"\\[SDC report\\] create_generated_clock $var_clk_name $var_clk_obj_point -master $var_src_name\"\n"
						"        create_generated_clock [get_pins ${SDC_TOP}${var_clk_obj_point}] \\\n"
						"            -name           ${var_clk_name} \\\n"
						"            -master_clock   [get_clocks ${var_src_name}] \\\n"
						"            -source         [${var_src_obj_type} ${SDC_TOP}${var_src_obj_point}] \\\n"
						"            -combinational \\\n"
						"            -add\n"
						"        set CMU_CLK_OBJ(${var_clk_name}) ${SDC_TOP}${var_clk_obj_point}\n"
						"    }\n"
						"\n"
						"#################################################################\n"
						"## Sub Block Constraint - 1. Unified Peri Loader\n"
						"#################################################################\n"
						"    foreach ip_entry $IP_INST_LIST {\n"
						"        set IP_ID   [lindex $ip_entry 0]\n"
						"        set ip_sdc  \"${IP_SDC_DIR}/[lindex $ip_entry 1]\"\n"
						"        set IP_HIER [string trimright [lindex $ip_entry 2] \"/\"]\n"
						"\n"
						"        array unset IP_CLK_NAME\n"
						"        array unset IP_CLK_OBJ\n"
						"        foreach clk_pair [lindex $ip_entry 3] {\n"
						"            set ip_clk_key [lindex $clk_pair 0]\n"
						"            set top_clk    [lindex $clk_pair 1]\n"
						"            set IP_CLK_NAME(${ip_clk_key}) ${top_clk}\n"
						"            set IP_CLK_OBJ(${ip_clk_key})  $CMU_CLK_OBJ(${top_clk})\n"
						"        }\n"
						"\n"
						"        puts \"IP_ID   : ${IP_ID} (HIER=${IP_HIER}, SDC=${ip_sdc})\"\n"
						"        source -e -v $ip_sdc\n"
						"    }\n"
						"\n"
						"#################################################################\n"
						"## IO CONSTRAINT (Canonical 6-Column Loop)\n"
						"#################################################################\n"
						"    for { set loop_idx 0 } { $loop_idx < $IO_NUM } { incr loop_idx } {\n"
						"        set var_io_sel      [lindex $IO_INFO ${loop_idx} 0]\n"
						"        set var_port_name   [lindex $IO_INFO ${loop_idx} 1]\n"
						"        set var_base_clk    [lindex $IO_INFO ${loop_idx} 2]\n"
						"        set var_min_delay   [expr [lindex $IO_INFO ${loop_idx} 3] * ${clock_ratio}]\n"
						"        set var_max_delay   [expr [lindex $IO_INFO ${loop_idx} 4] * ${clock_ratio}]\n"
						"        set var_extra_opts  [lindex $IO_INFO ${loop_idx} 5]\n"
						"        set var_ports       [get_ports -quiet ${var_port_name}]\n"
						"        if {[sizeof_collection $var_ports] == 0} { continue }\n"
						"        set var_cmd [expr {$var_io_sel eq \"in\" ? \"set_input_delay\" : \"set_output_delay\"}]\n"
						"        eval $var_cmd -min $var_min_delay -clock \\[get_clocks $var_base_clk\\] \\$var_ports $var_extra_opts\n"
						"        eval $var_cmd -max $var_max_delay -clock \\[get_clocks $var_base_clk\\] \\$var_ports $var_extra_opts\n"
						"    }\n"
						"\n"
						"#################################################################\n"
						"## CASE ANALYSIS, EXCEPTIONS & CLOCK GROUPS\n"
						"#################################################################\n"
						"\n"
						"    ## set_false_path Reset Sync FF List\n"
						"    for { set loop_idx 0 } { $loop_idx < $RST_SYNC_FF_NUM } { incr loop_idx } {\n"
						"        set var_obj_point [lindex $RST_SYNC_FF_OBJ ${loop_idx}]\n"
						"        set_false_path -to [get_pins ${var_obj_point}]\n"
						"        puts \"\\[SDC report : Reset\\] set_false_path -to $var_obj_point\"\n"
						"    }\n"
						"\n"
						"    ## Clock Groupt\n"
						"    set clk_grp_cmd \"set_clock_groups -asynchronous\"\n"
						"    for { set loop_idx 0 } { $loop_idx < $CLK_IN_NUM } { incr loop_idx } {\n"
						"        set var_clk_name        [lindex $CLK_IN_INFO $loop_idx 0]\n"
						"        set clk_grp_cmd [concat $clk_grp_cmd \"-group \\[get_clocks $var_clk_name\\]\"]\n"
						"    }\n"
						"    eval $clk_grp_cmd\n"
						"    puts \"\\[SDC report : Clock group\\] $clk_grp_cmd\"\n"
						"\n"
						"#################################################################\n"
						"## Sub Block Constraint - 2. Non-Peri Sub-SDCs\n"
						"#################################################################\n"
						"    foreach non_peri_sdc $NON_PERI_SDC_LIST {\n"
						"        source -echo -verbose \"${NON_PERI_SDC_DIR}/${non_peri_sdc}\"\n"
						"    }\n"
						"\n"
						"#################################################################\n"
						"## IDEAL LIST\n"
						"#################################################################\n"
						"    if {[info exists synopsys_program_name] && $synopsys_program_name == \"dc_shell\"} {\n"
						"        set_dont_touch_network [all_clocks]\n"
						"        for { set loop_idx 0 } { $loop_idx < $IDEAL_NET_NUM } { incr loop_idx } {\n"
						"            set var_obj_type  [lindex $IDEAL_NET_OBJ ${loop_idx} 0]\n"
						"            set var_obj_point [lindex $IDEAL_NET_OBJ ${loop_idx} 1]\n"
						"            set_ideal_network -no_propagate [${var_obj_type} ${var_obj_point}]\n"
						"            puts \"set_ideal_network : $var_obj_point\"\n"
						"        }\n"
						"    }\n"
						"\n"
						"####################### SDC END ###############################\n");
				}

				//-----
				// Function: Local::SdcEnvironment()
				// Changed: 15.12.2026 — Emit CMU_DIV_SRC_NUM and CMU_OUT_SRC_NUM (ROA_TOP_261215.sdc).
				// Changed: 12.12.2026 — Write the empty non-peri SDC list between IP_INST_LIST and IO_INFO.
				// Changed: 12.12.2026 — Write RST_SYNC_FF_OBJ and RST_SYNC_FF_NUM after IO_INFO.
				// Changed: 12.12.2026 — Write IO_INFO and IO_NUM after IP_INST_LIST.
				// Changed: 12.12.2026 — Write IP_SDC_DIR and IP_INST_LIST after the CMU tables.
				// Changed: 11.12.2026 — Replaces ClkInBlock. Write the SDC Environment banner and all three sections.
				// Date: 10.12.2026
				// ROA_TOP_261210.sdc lines 28-36. The block is written even with no rows.
				//-----
				QString SdcEnvironment(TopSdcTables const& tables)
				{
					QStringList clkInRows;
					for (ClkInRow const& row : tables.ClkIn)
					{
						clkInRows.append(QStringLiteral("%1 %2 %3 %4")
							.arg(TclQuote(row.ClockName),
								TclQuote(row.ObjectType),
								TclQuote(row.ObjectInstanceHier),
								TclNumber(row.FreqMHz)));
					}

					QStringList divSrcRows;
					for (SourceRow const& row : tables.CmuDivSrc)
					{
						divSrcRows.append(QStringLiteral("%1 %2 %3")
							.arg(TclQuote(row.ClockName),
								TclQuote(row.ObjectType),
								TclQuote(row.ObjectInstanceHier)));
					}

					QStringList divRows;
					for (DividerRow const& row : tables.CmuDiv)
					{
						divRows.append(QStringLiteral("%1 %2 %3 %4")
							.arg(TclNumber(row.SourceIdx),
								TclQuote(row.ClockName),
								TclQuote(row.ObjectInstanceHier),
								TclNumber(row.Divide)));
					}

					QStringList outSrcRows;
					for (SourceRow const& row : tables.CmuOutSrc)
					{
						outSrcRows.append(QStringLiteral("%1 %2 %3")
							.arg(TclQuote(row.ClockName),
								TclQuote(row.ObjectType),
								TclQuote(row.ObjectInstanceHier)));
					}

					QStringList outRows;
					for (OutputRow const& row : tables.CmuOut)
					{
						outRows.append(QStringLiteral("%1 %2 %3")
							.arg(TclNumber(row.SourceIdx),
								TclQuote(row.ClockName),
								TclQuote(row.ObjectInstanceHier)));
					}

					QString text;
					text += QStringLiteral("#################################################################\n");
					text += QStringLiteral("## SDC Environment Start\n");
					text += QStringLiteral("#################################################################\n");
					text += QStringLiteral("\n");
					text += QStringLiteral("    ##-----------------------------------------------------------\n");
					text += QStringLiteral("    ## 1. Input / Primary Clock Table\n");
					text += QStringLiteral("    ## CLK_IN_INFO : { Clock_name  Object_Type  Object_instance_hier  Freq(MHz) }\n");
					AppendSet(text, QStringLiteral("CLK_IN_INFO"), clkInRows, QStringLiteral("CLK_IN_NUM"));
					text += QStringLiteral("\n");
					text += QStringLiteral("    ##-----------------------------------------------------------\n");
					text += QStringLiteral("    ## 2. CMU Clock Divider Table (Indexed Format)\n");
					// Changed: 15.12.2026 — Emit CMU_DIV_SRC_NUM for Find Leafcell loops (ROA_TOP.sdc).
					text += QStringLiteral("    ## CMU_DIV_SRC_INFO : { Clock_Name  Object_Type  Object_instance_hier }\n");
					AppendSet(text, QStringLiteral("CMU_DIV_SRC_INFO"), divSrcRows, QStringLiteral("CMU_DIV_SRC_NUM"));
					text += QStringLiteral("    ## CMU_DIV_INFO : { Source_Idx  Clock_Name  Object_instance_hier  Divide }\n");
					AppendSet(text, QStringLiteral("CMU_DIV_INFO"), divRows, QStringLiteral("CMU_DIV_NUM"));
					text += QStringLiteral("\n");
					text += QStringLiteral("    ##-----------------------------------------------------------\n");
					text += QStringLiteral("    ## 3. CMU Output Clock Table (Indexed Format)\n");
					// Changed: 15.12.2026 — Emit CMU_OUT_SRC_NUM for Find Leafcell loops (ROA_TOP.sdc).
					text += QStringLiteral("    ## CMU_OUT_SRC_INFO : { Clock_Name  Object_Type  Object_instance_hier }\n");
					AppendSet(text, QStringLiteral("CMU_OUT_SRC_INFO"), outSrcRows, QStringLiteral("CMU_OUT_SRC_NUM"));
					text += QStringLiteral("    ## CMU_OUT_INFO : { Source_Idx  Clock_Name  Object_instance_hier }\n");
					AppendSet(text, QStringLiteral("CMU_OUT_INFO"), outRows, QStringLiteral("CMU_OUT_NUM"));

					// Changed: 12.12.2026 — Section 4 lists instantiation SDC files and CMU_OUT clock names.
					QStringList ipRows;
					for (IpInstRow const& row : tables.IpInst)
					{
						QStringList pairs;
						for (IpClockPair const& clock : row.Clocks)
						{
							pairs.append(QStringLiteral("{%1 %2}")
								.arg(TclWord(clock.Key), TclWord(clock.TopName)));
						}

						QString const clockList = pairs.isEmpty()
							? QStringLiteral("{ }")
							: QStringLiteral("{ %1 }").arg(pairs.join(QLatin1Char(' ')));
						ipRows.append(QStringLiteral("%1 %2 %3 %4")
							.arg(TclQuote(row.Id), TclQuote(row.SdcFile), TclQuote(row.Hier), clockList));
					}

					text += QStringLiteral("\n");
					text += QStringLiteral("    ##-----------------------------------------------------------\n");
					text += QStringLiteral("    ## 4. Unified Sub-IP Instance Table (Lifted write_sdc Sub-SDCs)\n");
					text += QStringLiteral("    ## IP_INST_LIST : { IP_ID   SDC_FILE   IP_HIER   { {IP_CLK_KEY TOP_CLK_NAME} ... } }\n");
					text += QStringLiteral("    set IP_SDC_DIR [file dirname [info script]]\n");
					AppendSet(text, QStringLiteral("IP_INST_LIST"), ipRows, QString());

					// Changed: 12.12.2026 — Section 5 is the empty non-peri list read by the copied command block.
					text += QStringLiteral("\n");
					text += QStringLiteral("    ##-----------------------------------------------------------\n");
					text += QStringLiteral("    ## 5. Non-Peri Subsystem SDC List (Existing Hand-Written Sub-SDCs)\n");
					text += QStringLiteral("    set NON_PERI_SDC_DIR [file dirname [info script]]\n");
					text += QStringLiteral("    set NON_PERI_SDC_LIST {}\n");

					// Changed: 14.12.2026 — Write the delay and option columns stored on TOP awm:IO_INFO.
					// Changed: 12.12.2026 — Section 6 lists top_if ports, split inout rows, and the traced base clock.
					QStringList ioRows;
					for (IoRow const& row : tables.IoInfo)
					{
						ioRows.append(QStringLiteral("%1 %2 %3 %4 %5 %6")
							.arg(TclQuote(row.Direction),
								TclQuote(row.Port),
								TclQuote(row.BaseClock),
								TclNumber(row.MinDelay),
								TclNumber(row.MaxDelay),
								TclQuote(row.ExtraOpt)));
					}

					text += QStringLiteral("\n");
					text += QStringLiteral("    ##-----------------------------------------------------------\n");
					text += QStringLiteral("    ## 6. IO Constraint Table (Canonical 6-Column Format)\n");
					text += QStringLiteral("    ## IO_INFO : { Direction  Port_Pattern  Base_Clock  Min_Delay(ns)  Max_Delay(ns)  Extra_Opts }\n");
					AppendSet(text, QStringLiteral("IO_INFO"), ioRows, QStringLiteral("IO_NUM"));

					// Changed: 12.12.2026 — Section 7 lists the pins marked on the port map.
					text += QStringLiteral("\n");
					text += QStringLiteral("    ##-----------------------------------------------------------\n");
					text += QStringLiteral("    ## 7. Reset Sync FF False-Path Table & Ideal Network Table\n");
					text += QStringLiteral("    set RST_SYNC_FF_OBJ {\n");
					for (QString const& path : tables.RstSync)
					{
						text += QStringLiteral("        %1\n").arg(TclQuote(path));
					}
					text += QStringLiteral("    }\n");
					text += QStringLiteral("    set RST_SYNC_FF_NUM [llength $RST_SYNC_FF_OBJ]\n");
					text += QStringLiteral("\n");
					text += QStringLiteral("    set IDEAL_NET_OBJ {\n");
					for (TopSdcTables::IdealNetRow const& row : tables.IdealNet)
					{
						text += QStringLiteral("        { %1 %2 }\n")
							.arg(TclQuote(row.ObjectType), TclQuote(row.ObjectInstanceHier));
					}
					text += QStringLiteral("    }\n");
					text += QStringLiteral("    set IDEAL_NET_NUM [llength $IDEAL_NET_OBJ]\n");
					return text;
				}

				//-----
				// Function: Local::ComponentXmlPath()
				// Date: 10.12.2026
				// Path of the chip component XML. Design cache wins over the project library.
				//-----
				QString ComponentXmlPath(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					VLNV const& componentVlnv)
				{
					if (!designHandler.isNull() && designHandler->containsInDesignCache(componentVlnv))
					{
						QString const path = designHandler->getPath(componentVlnv);
						if (!path.isEmpty())
						{
							return path;
						}
					}

					if (!projectLibraryHandler.isNull())
					{
						return projectLibraryHandler->getPath(componentVlnv);
					}

					return QString();
				}

				//-----
				// Function: Local::FileTypeIsSdc()
				// Date: 12.12.2026
				// True when one fileType equals sdc, ignoring case.
				//-----
				bool FileTypeIsSdc(QSharedPointer<AL_IPXACTModels::File> const& file)
				{
					if (file.isNull() || file->getFileTypes().isNull())
					{
						return false;
					}

					for (QString const& fileType : *file->getFileTypes())
					{
						if (fileType.compare(QStringLiteral("sdc"), Qt::CaseInsensitive) == 0)
						{
							return true;
						}
					}

					return false;
				}

				//-----
				// Function: Local::IsClockBusType()
				// Date: 12.12.2026
				// True when the bus type is asicland:if_clock:clock:1.0.
				//-----
				bool IsClockBusType(QSharedPointer<AL_IPXACTModels::BusInterface> const& bus)
				{
					if (bus.isNull())
					{
						return false;
					}

					VLNV const busType = bus->getBusType();
					return busType.getVendor() == QStringLiteral("asicland")
						&& busType.getLibrary() == QStringLiteral("if_clock")
						&& busType.getName() == QStringLiteral("clock")
						&& busType.getVersion() == QStringLiteral("1.0");
				}

				//-----
				// Function: Local::PhysicalNameOfLogical()
				// Date: 12.12.2026
				// Physical port mapped from one logical port. An absent map is empty.
				//-----
				QString PhysicalNameOfLogical(
					QSharedPointer<AL_IPXACTModels::BusInterface> const& bus,
					QString const& logicalName)
				{
					if (bus.isNull() || bus->getAbstractionTypes().isNull() || logicalName.isEmpty())
					{
						return QString();
					}

					for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
						*bus->getAbstractionTypes())
					{
						if (abstraction.isNull() || abstraction->getPortMaps().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
						{
							if (portMap.isNull()
								|| portMap->getLogicalPort().isNull()
								|| portMap->getPhysicalPort().isNull())
							{
								continue;
							}

							if (portMap->getLogicalPort()->name_ == logicalName)
							{
								return portMap->getPhysicalPort()->name_;
							}
						}
					}

					return QString();
				}

				//-----
				// Function: Local::LogicalPortIsOut()
				// Date: 12.12.2026
				// True when the physical port mapped from this logical port has direction out.
				//-----
				bool LogicalPortIsOut(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QSharedPointer<AL_IPXACTModels::BusInterface> const& bus,
					QString const& logicalName)
				{
					if (component.isNull())
					{
						return false;
					}

					QString const physicalName = PhysicalNameOfLogical(bus, logicalName);
					if (physicalName.isEmpty())
					{
						return false;
					}

					QSharedPointer<AL_IPXACTModels::Port> const port = component->getPort(physicalName);
					return !port.isNull() && port->getDirection() == AL_IPXACTModels::DirectionTypes::OUT;
				}

				//-----
				// Function: Local::ClockLogicalOnBus()
				// Date: 12.12.2026
				// Logical name of the first mapped physical port that does not end in _en.
				//-----
				QString ClockLogicalOnBus(QSharedPointer<AL_IPXACTModels::BusInterface> const& bus)
				{
					if (bus.isNull() || bus->getAbstractionTypes().isNull())
					{
						return QString();
					}

					for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
						*bus->getAbstractionTypes())
					{
						if (abstraction.isNull() || abstraction->getPortMaps().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
						{
							if (portMap.isNull()
								|| portMap->getLogicalPort().isNull()
								|| portMap->getPhysicalPort().isNull())
							{
								continue;
							}

							if (portMap->getPhysicalPort()->name_.endsWith(QStringLiteral("_en")))
							{
								continue;
							}

							return portMap->getLogicalPort()->name_;
						}
					}

					return QString();
				}

				//-----
				// Function: Local::CmuOutClockName()
				// Date: 12.12.2026
				// Clock name of the CMU_OUT row whose generated path equals path. A miss is empty.
				//-----
				QString CmuOutClockName(QVector<OutputRow> const& rows, QString const& path)
				{
					for (OutputRow const& row : rows)
					{
						if (row.ObjectInstanceHier == path)
						{
							return row.ClockName;
						}
					}

					return QString();
				}

				//! Physical clock key on one asicland:if_clock:clock:1.0 bus. Added: 12.12.2026
				struct IpClockKey
				{
					QString Physical;
					QString Logical;
					QString BusName;
				};

				//-----
				// Function: Local::ParameterValueById()
				// Date: 16.12.2026
				// Parameter value whose valueId matches, or empty.
				//-----
				QString ParameterValueById(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& valueId)
				{
					if (component.isNull() || valueId.isEmpty() || component->getParameters().isNull())
					{
						return QString();
					}

					for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : *component->getParameters())
					{
						if (!parameter.isNull() && parameter->getValueId() == valueId)
						{
							return parameter->getValue();
						}
					}

					return QString();
				}

				//-----
				// Function: Local::ResolveInstanceIpId()
				// Date: 16.12.2026
				// Instance IP_ID from CEV, uuid owner parameter, or component default.
				//-----
				QString ResolveInstanceIpId(
					QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance,
					QSharedPointer<AL_IPXACTModels::Component const> const& instanceComponent,
					QSharedPointer<AL_IPXACTModels::Component const> const& designOwner)
				{
					QString value;
					if (!instance.isNull()
						&& !instance->getComponentRef().isNull()
						&& instance->getComponentRef()->hasConfigurableElementValue(QStringLiteral("IP_ID")))
					{
						value = instance->getComponentRef()->getSingleConfigurableElementValue(QStringLiteral("IP_ID"));
					}

					if (value.isEmpty())
					{
						return ParameterValueById(instanceComponent, QStringLiteral("IP_ID"));
					}

					QString const fromOwner = ParameterValueById(designOwner, value);
					if (!fromOwner.isEmpty())
					{
						return fromOwner;
					}

					return value;
				}

				//-----
				// Function: Local::PortMapPresentForIpId()
				// Date: 16.12.2026
				// True when isPresent is empty, ipId is empty, or isPresent compares equal to ipId.
				//-----
				bool PortMapPresentForIpId(
					QSharedPointer<AL_IPXACTModels::PortMap> const& portMap,
					QString const& ipId)
				{
					if (portMap.isNull())
					{
						return false;
					}

					QString const isPresent = portMap->getIsPresent().trimmed();
					if (isPresent.isEmpty() || ipId.isEmpty())
					{
						return true;
					}

					QRegularExpression const presentRe(QStringLiteral("^(\\S+)\\s*==\\s*(\\S+)$"));
					QRegularExpressionMatch const match = presentRe.match(isPresent);
					if (!match.hasMatch())
					{
						return true;
					}

					QString const left = match.captured(1);
					QString const right = match.captured(2);
					if (left == QStringLiteral("IP_ID") || left.startsWith(QStringLiteral("uuid_")))
					{
						return right == ipId;
					}

					return true;
				}

				//-----
				// Function: Local::IpClockKeys()
				// Changed: 16.12.2026 — Filter portMaps by resolved IP_ID isPresent (qspi0_* when IP_ID==0).
				// Changed: 12.12.2026 — Log each clock 1.0 physical port kept for IP_INST_LIST.
				// Date: 12.12.2026
				// Physical ports on clock 1.0 buses. Names ending in _en are omitted.
				// Empty ipId keeps every map (IO clock path).
				//-----
				QVector<IpClockKey> IpClockKeys(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& ipId = QString())
				{
					QVector<IpClockKey> keys;
					if (component.isNull() || component->getBusInterfaces().isNull())
					{
						// Changed: 12.12.2026 — Report a component that has no bus list to search.
						ALOGD(QStringLiteral("clock keys missing component or bus list"));
						return keys;
					}

					QSet<QString> seen;
					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
					{
						if (!IsClockBusType(bus) || bus->getAbstractionTypes().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
							*bus->getAbstractionTypes())
						{
							if (abstraction.isNull() || abstraction->getPortMaps().isNull())
							{
								continue;
							}

							for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
							{
								if (portMap.isNull()
									|| portMap->getPhysicalPort().isNull()
									|| portMap->getLogicalPort().isNull()
									|| !PortMapPresentForIpId(portMap, ipId))
								{
									continue;
								}

								QString const physical = portMap->getPhysicalPort()->name_;
								QString const logical = portMap->getLogicalPort()->name_;
								if (physical.isEmpty()
									|| logical.isEmpty()
									|| physical.endsWith(QStringLiteral("_en"))
									|| seen.contains(physical))
								{
									continue;
								}

								seen.insert(physical);
								IpClockKey key;
								key.Physical = physical;
								key.Logical = logical;
								key.BusName = bus->name();
								keys.append(key);
								// Changed: 12.12.2026 — Log the physical port, logical port, and bus kept as a clock key.
								ALOGD(QStringLiteral("clock key component=%1 bus=%2 physical=%3 logical=%4 ipId=%5")
									.arg(component->getVlnv().toString(), key.BusName, key.Physical, key.Logical,
										ipId.isEmpty() ? QStringLiteral("(none)") : ipId));
							}
						}
					}

					// Changed: 12.12.2026 — Log how many clock keys this component contributed.
					ALOGD(QStringLiteral("clock keys component=%1 count=%2")
						.arg(component->getVlnv().toString(), QString::number(keys.size())));
					return keys;
				}

				//! One instantiation fileSet SDC basename for IP_INST_LIST. Added: 15.12.2026
				struct InstantiationSdcFile
				{
					QString BaseName;
				};

				//-----
				// Function: Local::InstantiationSdcFiles()
				// Changed: 16.12.2026 — Keep the basename only. IP_CLK_KEY comes from CMU_OUT ipClkKey.
				// Changed: 15.12.2026 — Also keep file->name() so create_clock keys can be parsed.
				// Date: 12.12.2026
				// SDC files in file sets referenced by component instantiations.
				//-----
				QVector<InstantiationSdcFile> InstantiationSdcFiles(
					QSharedPointer<AL_IPXACTModels::Component const> const& component)
				{
					QVector<InstantiationSdcFile> files;
					if (component.isNull()
						|| component->getComponentInstantiations().isNull()
						|| component->getFileSets().isNull())
					{
						return files;
					}

					for (QSharedPointer<AL_IPXACTModels::ComponentInstantiation> const& instantiation :
						*component->getComponentInstantiations())
					{
						if (instantiation.isNull() || instantiation->getFileSetReferences().isNull())
						{
							continue;
						}

						for (QString const& fileSetName : *instantiation->getFileSetReferences())
						{
							QSharedPointer<AL_IPXACTModels::FileSet> const fileSet = component->getFileSet(fileSetName);
							if (fileSet.isNull() || fileSet->getFiles().isNull())
							{
								continue;
							}

							for (QSharedPointer<AL_IPXACTModels::File> const& file : *fileSet->getFiles())
							{
								if (!FileTypeIsSdc(file))
								{
									continue;
								}

								QString const baseName = QFileInfo(file->name()).fileName();
								if (baseName.isEmpty())
								{
									continue;
								}

								InstantiationSdcFile item;
								item.BaseName = baseName;
								files.append(item);
							}
						}
					}

					return files;
				}

				//-----
				// Function: Local::ActiveEndpoints()
				// Date: 12.12.2026
				// The first activeInterface is stored separately from the rest of the list.
				//-----
				QVector<QSharedPointer<AL_IPXACTModels::ActiveInterface>> ActiveEndpoints(
					QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection)
				{
					QVector<QSharedPointer<AL_IPXACTModels::ActiveInterface>> endpoints;
					if (interconnection.isNull())
					{
						return endpoints;
					}

					QSharedPointer<AL_IPXACTModels::ActiveInterface> const start = interconnection->getStartInterface();
					if (!start.isNull())
					{
						endpoints.append(start);
					}

					if (!interconnection->getActiveInterfaces().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active :
							*interconnection->getActiveInterfaces())
						{
							if (!active.isNull())
							{
								endpoints.append(active);
							}
						}
					}

					return endpoints;
				}

				//-----
				// Function: Local::FollowCmuDriver()
				// Changed: 12.12.2026 — Read the start interface and keep only a pin listed in CMU_OUT_INFO.
				// Changed: 12.12.2026 — Log the CMU pin path, bundle hop, and driver match or miss.
				// Date: 12.12.2026
				// Follow one logical clock inside the CMU design until it touches a CMU_OUT pin.
				// A bundle output hops to the bus of the same name. Hier interfaces are not followed.
				//-----
				QString FollowCmuDriver(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QVector<OutputRow> const& cmuOut,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& instanceHier,
					QString const& instanceName,
					QString const& busName,
					QString const& logicalName,
					QSet<QString>& visited)
				{
					if (design.isNull() || instanceName.isEmpty() || busName.isEmpty() || logicalName.isEmpty())
					{
						// Changed: 12.12.2026 — Log a CMU step that has no design, instance, bus, or logical name.
						ALOGD(QStringLiteral("CMU driver stop empty instance=%1 bus=%2 logical=%3")
							.arg(instanceName, busName, logicalName));
						return QString();
					}

					QString const visitKey = instanceName + QLatin1Char('|') + busName + QLatin1Char('|') + logicalName;
					if (visited.contains(visitKey))
					{
						// Changed: 12.12.2026 — Log a CMU instance/bus/logical that was already traced.
						ALOGD(QStringLiteral("CMU driver already visited %1").arg(visitKey));
						return QString();
					}

					visited.insert(visitKey);
					QString const herePath = PrefixedHier(instanceHier, instanceName + QLatin1Char('/') + busName);
					QString const here = CmuOutClockName(cmuOut, herePath);
					// Changed: 12.12.2026 — Log the pin path compared with CMU_OUT_INFO.
					ALOGD(QStringLiteral("CMU driver instance=%1 bus=%2 logical=%3 path=%4 clock=%5")
						.arg(instanceName, busName, logicalName, herePath,
							here.isEmpty() ? QStringLiteral("(none)") : here));
					if (!here.isEmpty())
					{
						return here;
					}

					QSharedPointer<AL_IPXACTModels::Component const> const component = ComponentOfInstance(
						designHandler,
						projectLibraryHandler,
						design,
						instanceName);
					QSharedPointer<AL_IPXACTModels::BusInterface> const bus = BusNamed(component, busName);
					if (LogicalPortIsOut(component, bus, logicalName) && logicalName != busName)
					{
						QSharedPointer<AL_IPXACTModels::BusInterface> const split = BusNamed(component, logicalName);
						QString const splitLogical = ClockLogicalOnBus(split);
						if (!split.isNull() && !splitLogical.isEmpty())
						{
							// Changed: 12.12.2026 — Log a hop from a bundle output onto the bus of the same logical name.
							ALOGD(QStringLiteral("CMU driver hop instance=%1 fromBus=%2 toBus=%3 logical=%4")
								.arg(instanceName, busName, logicalName, splitLogical));
							QString const hopped = FollowCmuDriver(
								designHandler,
								projectLibraryHandler,
								cmuOut,
								design,
								instanceHier,
								instanceName,
								logicalName,
								splitLogical,
								visited);
							if (!hopped.isEmpty())
							{
								return hopped;
							}

							// Changed: 12.12.2026 — Log a bundle hop that did not reach a CMU_OUT pin.
							ALOGD(QStringLiteral("CMU driver hop miss instance=%1 toBus=%2").arg(instanceName, logicalName));
						}
						else
						{
							// Changed: 12.12.2026 — Log an output logical port that has no same-named bus to hop onto.
							ALOGD(QStringLiteral("CMU driver no split bus instance=%1 logical=%2")
								.arg(instanceName, logicalName));
						}
					}

					if (design->getInterconnections().isNull())
					{
						// Changed: 12.12.2026 — Log a CMU design that has no interconnections.
						ALOGD(QStringLiteral("CMU driver no interconnections design=%1").arg(design->getVlnv().toString()));
						return QString();
					}

					for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
						*design->getInterconnections())
					{
						// Changed: 12.12.2026 — The first activeInterface is getStartInterface(), not only the active list.
						QVector<QSharedPointer<AL_IPXACTModels::ActiveInterface>> const endpoints =
							ActiveEndpoints(interconnection);
						bool touches = false;
						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active : endpoints)
						{
							if (active->getComponentReference() == instanceName
								&& active->getBusReference() == busName)
							{
								touches = true;
								break;
							}
						}

						if (!touches)
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& driver : endpoints)
						{
							if (driver->getComponentReference() == instanceName
								&& driver->getBusReference() == busName)
							{
								continue;
							}

							QString const driverPath = PrefixedHier(
								instanceHier,
								driver->getComponentReference() + QLatin1Char('/') + driver->getBusReference());
							QString const driverName = CmuOutClockName(cmuOut, driverPath);
							// Changed: 12.12.2026 — Log the other end of this net against CMU_OUT_INFO.
							ALOGD(QStringLiteral("CMU driver net %1/%2 -> %3 clock=%4")
								.arg(instanceName, busName, driverPath,
									driverName.isEmpty() ? QStringLiteral("(none)") : driverName));
							if (!driverName.isEmpty())
							{
								return driverName;
							}

							// Changed: 12.12.2026 — A pin that is not in CMU_OUT_INFO is not opened.
							ALOGD(QStringLiteral("CMU driver skip not in CMU_OUT %1")
								.arg(driverPath));
						}
					}

					// Changed: 12.12.2026 — Log a CMU step that never touched a CMU_OUT pin.
					ALOGD(QStringLiteral("CMU driver miss instance=%1 bus=%2 logical=%3")
						.arg(instanceName, busName, logicalName));
					return QString();
				}

				//-----
				// Function: Local::FollowInsideCmu()
				// Changed: 12.12.2026 — Read the start interface on the CMU hier bus.
				// Changed: 12.12.2026 — Log entry into CMU_TOP and whether the hier bus is found.
				// Date: 12.12.2026
				// Enter the CMU_TOP design at its hierarchical clock bus and stay in that design.
				//-----
				QString FollowInsideCmu(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QVector<OutputRow> const& cmuOut,
					QSharedPointer<AL_IPXACTModels::Component const> const& cmuComponent,
					QString const& cmuInstanceHier,
					QString const& entryBus,
					QString const& logicalName)
				{
					// Changed: 12.12.2026 — Log the CMU_TOP component, instance path, entry bus, and logical clock.
					ALOGD(QStringLiteral("CMU enter component=%1 hier=%2 bus=%3 logical=%4")
						.arg(cmuComponent.isNull() ? QString() : cmuComponent->getVlnv().toString(),
							cmuInstanceHier, entryBus, logicalName));
					if (cmuComponent.isNull() || cmuComponent->getHierViews().isEmpty())
					{
						// Changed: 12.12.2026 — Log a CMU_TOP component that has no hierarchical view.
						ALOGD(QStringLiteral("CMU enter stop no hierarchical view"));
						return QString();
					}

					QSharedPointer<AL_IPXACTModels::Design const> const design = DesignOf(
						designHandler,
						projectLibraryHandler,
						cmuComponent->getHierRef(cmuComponent->getHierViews().first()));
					if (design.isNull() || design->getInterconnections().isNull())
					{
						// Changed: 12.12.2026 — Log a CMU_TOP view whose design could not be opened.
						ALOGD(QStringLiteral("CMU enter stop design missing hierRef=%1")
							.arg(cmuComponent->getHierRef(cmuComponent->getHierViews().first()).toString()));
						return QString();
					}

					QSet<QString> visited;
					for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
						*design->getInterconnections())
					{
						if (interconnection.isNull() || interconnection->getHierInterfaces().isNull())
						{
							continue;
						}

						bool enters = false;
						for (QSharedPointer<AL_IPXACTModels::HierInterface> const& hier :
							*interconnection->getHierInterfaces())
						{
							if (!hier.isNull() && hier->getBusReference() == entryBus)
							{
								enters = true;
								break;
							}
						}

						if (!enters)
						{
							continue;
						}

						// Changed: 12.12.2026 — The combiner on this hier bus is often only getStartInterface().
						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active :
							ActiveEndpoints(interconnection))
						{
							// Changed: 12.12.2026 — Log the instance inside CMU_TOP that the hier bus connects to.
							ALOGD(QStringLiteral("CMU enter active %1/%2 logical=%3")
								.arg(active->getComponentReference(), active->getBusReference(), logicalName));
							QString const found = FollowCmuDriver(
								designHandler,
								projectLibraryHandler,
								cmuOut,
								design,
								cmuInstanceHier,
								active->getComponentReference(),
								active->getBusReference(),
								logicalName,
								visited);
							if (!found.isEmpty())
							{
								// Changed: 12.12.2026 — Log the CMU_OUT clock name found from this hier entry.
								ALOGD(QStringLiteral("CMU enter hit clock=%1").arg(found));
								return found;
							}
						}
					}

					// Changed: 12.12.2026 — Log a hier bus that never reached a CMU_OUT pin.
					ALOGD(QStringLiteral("CMU enter miss bus=%1 logical=%2 design=%3")
						.arg(entryBus, logicalName, design->getVlnv().toString()));
					return QString();
				}

				//! Slave bus and logical after a master→slave physical bridge. Added: 16.12.2026
				struct BridgedClockBus
				{
					QString BusName;
					QString LogicalName;
				};

				//-----
				// Function: Local::PhysicalClockStem()
				// Date: 16.12.2026
				// Strip a leading i_ or o_ so o_hclk and i_hclk share one stem.
				//-----
				QString PhysicalClockStem(QString const& physicalName)
				{
					if (physicalName.startsWith(QStringLiteral("i_"))
						|| physicalName.startsWith(QStringLiteral("o_")))
					{
						return physicalName.mid(2);
					}

					return physicalName;
				}

				//-----
				// Function: Local::PhysicalClocksMatch()
				// Date: 16.12.2026
				// Exact physical name, or i_/o_ stem pair for combiner/splitter RTL assigns.
				//-----
				bool PhysicalClocksMatch(QString const& left, QString const& right)
				{
					if (left.isEmpty() || right.isEmpty())
					{
						return false;
					}

					if (left == right)
					{
						return true;
					}

					QString const leftStem = PhysicalClockStem(left);
					QString const rightStem = PhysicalClockStem(right);
					return !leftStem.isEmpty() && leftStem == rightStem;
				}

				//! One non-_en clock map on a bus. Added: 16.12.2026
				struct ClockPortMap
				{
					QString Logical;
					QString Physical;
				};

				//-----
				// Function: Local::NonEnClockPortMaps()
				// Date: 16.12.2026
				// Logical/physical pairs on a clock bus excluding *_en.
				//-----
				QVector<ClockPortMap> NonEnClockPortMaps(
					QSharedPointer<AL_IPXACTModels::BusInterface> const& bus)
				{
					QVector<ClockPortMap> maps;
					if (bus.isNull() || bus->getAbstractionTypes().isNull())
					{
						return maps;
					}

					for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
						*bus->getAbstractionTypes())
					{
						if (abstraction.isNull() || abstraction->getPortMaps().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
						{
							if (portMap.isNull()
								|| portMap->getLogicalPort().isNull()
								|| portMap->getPhysicalPort().isNull())
							{
								continue;
							}

							QString const physical = portMap->getPhysicalPort()->name_;
							QString const logical = portMap->getLogicalPort()->name_;
							if (physical.isEmpty()
								|| logical.isEmpty()
								|| physical.endsWith(QStringLiteral("_en")))
							{
								continue;
							}

							ClockPortMap item;
							item.Logical = logical;
							item.Physical = physical;
							maps.append(item);
						}
					}

					return maps;
				}

				//-----
				// Function: Local::BridgeMasterToSlaveClock()
				// Date: 16.12.2026
				// From a master clock bus, continue on a slave bus with the same or paired physical.
				//-----
				BridgedClockBus BridgeMasterToSlaveClock(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QSharedPointer<AL_IPXACTModels::BusInterface> const& masterBus,
					QString const& logicalName)
				{
					BridgedClockBus bridged;
					if (component.isNull()
						|| masterBus.isNull()
						|| component->getBusInterfaces().isNull()
						|| masterBus->getInterfaceMode() != General::MASTER)
					{
						return bridged;
					}

					QString const masterPhysical = PhysicalNameOfLogical(masterBus, logicalName);
					if (masterPhysical.isEmpty())
					{
						return bridged;
					}

					QVector<ClockPortMap> const masterMaps = NonEnClockPortMaps(masterBus);
					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
					{
						if (bus.isNull()
							|| bus == masterBus
							|| !IsClockBusType(bus)
							|| bus->getInterfaceMode() != General::SLAVE)
						{
							continue;
						}

						QVector<ClockPortMap> const slaveMaps = NonEnClockPortMaps(bus);
						for (ClockPortMap const& slaveMap : slaveMaps)
						{
							if (PhysicalClocksMatch(masterPhysical, slaveMap.Physical))
							{
								bridged.BusName = bus->name();
								bridged.LogicalName = slaveMap.Logical;
								return bridged;
							}
						}

						if (masterMaps.size() == 1 && slaveMaps.size() == 1)
						{
							bridged.BusName = bus->name();
							bridged.LogicalName = slaveMaps.first().Logical;
							return bridged;
						}
					}

					return bridged;
				}

				//-----
				// Function: Local::TraceIpClockToCmu()
				// Changed: 16.12.2026 — Bridge master→slave clock buses before giving up (QSPI/SPI wrap).
				// Changed: 12.12.2026 — Climb through the start interface until the chip library design, then enter only CMU_TOP.
				// Changed: 12.12.2026 — Log each climb, chip driver check, and miss.
				// Date: 12.12.2026
				// Climb hier interfaces to the chip. Enter only a CMU_TOP driver, then match a CMU_OUT name.
				//-----
				QString TraceIpClockToCmu(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QVector<OutputRow> const& cmuOut,
					QVector<HierFrame> const& ancestors,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QSharedPointer<AL_IPXACTModels::Component const> const& designOwner,
					QString const& instanceHier,
					QString const& instanceName,
					QString const& busName,
					QString const& logicalName,
					QSet<QString>& visited)
				{
					QString const designName = design.isNull() ? QString() : design->getVlnv().toString();
					// Changed: 12.12.2026 — Log the design, instance, bus, and logical clock being traced.
					ALOGD(QStringLiteral("trace design=%1 hier=%2 instance=%3 bus=%4 logical=%5 ancestors=%6")
						.arg(designName, instanceHier, instanceName, busName, logicalName,
							QString::number(ancestors.size())));
					if (design.isNull() || design->getInterconnections().isNull()
						|| instanceName.isEmpty() || busName.isEmpty() || logicalName.isEmpty())
					{
						// Changed: 12.12.2026 — Log a trace that cannot start.
						ALOGD(QStringLiteral("trace stop empty design=%1 instance=%2 bus=%3 logical=%4")
							.arg(designName, instanceName, busName, logicalName));
						return QString();
					}

					QString const visitKey = design->getVlnv().toString()
						+ QLatin1Char('|') + instanceName
						+ QLatin1Char('|') + busName
						+ QLatin1Char('|') + logicalName;
					if (visited.contains(visitKey))
					{
						// Changed: 12.12.2026 — Log a design/instance/bus/logical that was already traced.
						ALOGD(QStringLiteral("trace already visited %1").arg(visitKey));
						return QString();
					}

					visited.insert(visitKey);
					for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
						*design->getInterconnections())
					{
						// Changed: 12.12.2026 — Include getStartInterface() so a single-active hier net is visible.
						QVector<QSharedPointer<AL_IPXACTModels::ActiveInterface>> const endpoints =
							ActiveEndpoints(interconnection);
						bool touches = false;
						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active : endpoints)
						{
							if (active->getComponentReference() == instanceName
								&& active->getBusReference() == busName)
							{
								touches = true;
								break;
							}
						}

						if (!touches || interconnection->getHierInterfaces().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::HierInterface> const& hier :
							*interconnection->getHierInterfaces())
						{
							if (hier.isNull() || hier->getBusReference().isEmpty())
							{
								continue;
							}

							if (ancestors.isEmpty())
							{
								// Changed: 12.12.2026 — Log a hier interface that cannot climb above the chip.
								ALOGD(QStringLiteral("trace hier bus=%1 stop above chip logical=%2")
									.arg(hier->getBusReference(), logicalName));
								continue;
							}

							QSharedPointer<AL_IPXACTModels::BusInterface> const ownerBus = BusNamed(
								designOwner,
								hier->getBusReference());
							if (PhysicalNameOfLogical(ownerBus, logicalName).isEmpty())
							{
								// Changed: 12.12.2026 — Log a parent bus that does not map this logical clock.
								ALOGD(QStringLiteral("trace hier bus=%1 has no logical=%2 owner=%3")
									.arg(hier->getBusReference(), logicalName,
										designOwner.isNull() ? QString() : designOwner->getVlnv().toString()));
								continue;
							}

							HierFrame const parent = ancestors.last();
							QVector<HierFrame> above = ancestors;
							above.removeLast();
							QString const parentInstance = instanceHier.section(QLatin1Char('/'), -1);
							if (parentInstance.isEmpty())
							{
								// Changed: 12.12.2026 — Log a climb whose parent instance name is empty.
								ALOGD(QStringLiteral("trace hier bus=%1 stop empty parent instance hier=%2")
									.arg(hier->getBusReference(), instanceHier));
								continue;
							}

							// Changed: 12.12.2026 — Log the climb from this design to the parent instance.
							ALOGD(QStringLiteral("trace climb hierBus=%1 parentInstance=%2 parentHier=%3 logical=%4")
								.arg(hier->getBusReference(), parentInstance, parent.InstanceHier, logicalName));
							return TraceIpClockToCmu(
								designHandler,
								projectLibraryHandler,
								cmuOut,
								above,
								parent.Design,
								parent.DesignOwner,
								parent.InstanceHier,
								parentInstance,
								hier->getBusReference(),
								logicalName,
								visited);
						}
					}

					// Changed: 12.12.2026 — Chip tracing starts only on the generation root whose library is chip.
					bool const atChip = ancestors.isEmpty()
						&& !designOwner.isNull()
						&& designOwner->getVlnv().getLibrary() == QStringLiteral("chip");
					if (ancestors.isEmpty())
					{
						ALOGD(QStringLiteral("trace root owner=%1 library=%2")
							.arg(designOwner.isNull() ? QString() : designOwner->getVlnv().toString(),
								designOwner.isNull() ? QString() : designOwner->getVlnv().getLibrary()));
					}

					for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
						*design->getInterconnections())
					{
						QVector<QSharedPointer<AL_IPXACTModels::ActiveInterface>> const endpoints =
							ActiveEndpoints(interconnection);
						bool touches = false;
						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active : endpoints)
						{
							if (active->getComponentReference() == instanceName
								&& active->getBusReference() == busName)
							{
								touches = true;
								break;
							}
						}

						if (!touches)
						{
							continue;
						}

						bool const hasHier = !interconnection->getHierInterfaces().isNull()
							&& !interconnection->getHierInterfaces()->isEmpty();
						if (hasHier && !ancestors.isEmpty())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& driver : endpoints)
						{
							if (driver->getComponentReference() == instanceName
								&& driver->getBusReference() == busName)
							{
								continue;
							}

							QSharedPointer<AL_IPXACTModels::Component const> const driverComponent =
								ComponentOfInstance(
									designHandler,
									projectLibraryHandler,
									design,
									driver->getComponentReference());
							QSharedPointer<AL_IPXACTModels::BusInterface> const driverBus = BusNamed(
								driverComponent,
								driver->getBusReference());
							if (atChip)
							{
								bool const isCmu = !driverComponent.isNull()
									&& driverComponent->getVlnv().getName() == QStringLiteral("CMU_TOP");
								bool const logicalOut = LogicalPortIsOut(driverComponent, driverBus, logicalName);
								// Changed: 12.12.2026 — Log each chip-level driver and whether it is CMU_TOP.
								ALOGD(QStringLiteral("trace chip driver component=%1 bus=%2 isCmu=%3 logicalOut=%4")
									.arg(driverComponent.isNull() ? QString() : driverComponent->getVlnv().toString(),
										driver->getBusReference(),
										isCmu ? QStringLiteral("yes") : QStringLiteral("no"),
										logicalOut ? QStringLiteral("yes") : QStringLiteral("no")));
								if (!isCmu || !logicalOut)
								{
									continue;
								}

								return FollowInsideCmu(
									designHandler,
									projectLibraryHandler,
									cmuOut,
									driverComponent,
									PrefixedHier(instanceHier, driver->getComponentReference()),
									driver->getBusReference(),
									logicalName);
							}

							if (ancestors.isEmpty())
							{
								// Changed: 12.12.2026 — The generation root is not the chip library, so other blocks are not traced.
								ALOGD(QStringLiteral("trace skip driver %1/%2 because the root library is not chip")
									.arg(driver->getComponentReference(), driver->getBusReference()));
								continue;
							}

							if (!LogicalPortIsOut(driverComponent, driverBus, logicalName))
							{
								// Changed: 12.12.2026 — Log a same-design driver whose logical port is not an output.
								ALOGD(QStringLiteral("trace skip not-out driver %1/%2 logical=%3")
									.arg(driver->getComponentReference(), driver->getBusReference(), logicalName));
								continue;
							}

							// Changed: 12.12.2026 — Log an output driver followed inside the same design.
							ALOGD(QStringLiteral("trace follow out driver %1/%2 logical=%3")
								.arg(driver->getComponentReference(), driver->getBusReference(), logicalName));
							QString const nested = TraceIpClockToCmu(
								designHandler,
								projectLibraryHandler,
								cmuOut,
								ancestors,
								design,
								designOwner,
								instanceHier,
								driver->getComponentReference(),
								driver->getBusReference(),
								logicalName,
								visited);
							if (!nested.isEmpty())
							{
								return nested;
							}
						}
					}

					// Changed: 16.12.2026 — Cross master→slave clock buses on combiner/splitter/clk_buf.
					QSharedPointer<AL_IPXACTModels::Component const> const currentComponent =
						ComponentOfInstance(designHandler, projectLibraryHandler, design, instanceName);
					QSharedPointer<AL_IPXACTModels::BusInterface> const currentBus =
						BusNamed(currentComponent, busName);
					BridgedClockBus const bridged = BridgeMasterToSlaveClock(
						currentComponent,
						currentBus,
						logicalName);
					if (!bridged.BusName.isEmpty() && !bridged.LogicalName.isEmpty())
					{
						ALOGD(QStringLiteral("trace bridge design=%1 instance=%2 fromBus=%3 fromLogical=%4 toBus=%5 toLogical=%6")
							.arg(designName, instanceName, busName, logicalName,
								bridged.BusName, bridged.LogicalName));
						QString const bridgedTop = TraceIpClockToCmu(
							designHandler,
							projectLibraryHandler,
							cmuOut,
							ancestors,
							design,
							designOwner,
							instanceHier,
							instanceName,
							bridged.BusName,
							bridged.LogicalName,
							visited);
						if (!bridgedTop.isEmpty())
						{
							return bridgedTop;
						}
					}

					// Changed: 12.12.2026 — Log a clock that never reached CMU_TOP.
					ALOGD(QStringLiteral("trace miss design=%1 instance=%2 bus=%3 logical=%4")
						.arg(designName, instanceName, busName, logicalName));
					return QString();
				}

				//-----
				// Function: Local::CollectIpInstances()
				// Changed: 16.12.2026 — IP_CLK_KEY is the CMU_OUT ipClkKey; pinRef when that attribute is empty.
				// Changed: 16.12.2026 — Pass resolved instance IP_ID into IpClockKeys for isPresent filtering.
				// Changed: 15.12.2026 — IP_CLK_KEY is create_clock -name from the IP SDC; physical is the fallback.
				// Changed: 12.12.2026 — Log CMU_OUT paths and each IP clock trace result.
				// Date: 12.12.2026
				// One IP_INST_LIST row per instantiation sdc file. Repeated designs stay separate paths.
				// A design already on this instance path is not entered again.
				//-----
				void CollectIpInstances(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& instanceHier,
					QSharedPointer<AL_IPXACTModels::Component const> const& designOwner,
					QVector<HierFrame> const& ancestors,
					TopSdcTables& tables)
				{
					if (design.isNull() || design->getComponentInstances().isNull())
					{
						return;
					}

					if (ancestors.isEmpty())
					{
						// Changed: 12.12.2026 — Log the generated CMU_OUT paths the IP clocks are matched against.
						ALOGD(QStringLiteral("CMU_OUT rows=%1").arg(tables.CmuOut.size()));
						for (OutputRow const& row : tables.CmuOut)
						{
							ALOGD(QStringLiteral("CMU_OUT clock=%1 path=%2")
								.arg(row.ClockName, row.ObjectInstanceHier));
						}
					}

					for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance :
						*design->getComponentInstances())
					{
						if (instance.isNull() || instance->getComponentRef().isNull())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::Component const> const child =
							ModelOf(designHandler, projectLibraryHandler, *instance->getComponentRef())
								.dynamicCast<AL_IPXACTModels::Component const>();
						if (child.isNull())
						{
							continue;
						}

						QString const childHier = PrefixedHier(instanceHier, instance->getInstanceName());
						QVector<InstantiationSdcFile> const sdcFiles = InstantiationSdcFiles(child);
						if (!sdcFiles.isEmpty())
						{
							QStringList sdcBaseNames;
							for (InstantiationSdcFile const& sdcFile : sdcFiles)
							{
								sdcBaseNames.append(sdcFile.BaseName);
							}

							// Changed: 12.12.2026 — Log an instance whose instantiation file set contains an sdc file.
							ALOGD(QStringLiteral("IP hier=%1 component=%2 files=%3")
								.arg(childHier, child->getVlnv().toString(), sdcBaseNames.join(QStringLiteral(","))));

							struct TracedIpClock
							{
								IpClockKey Key;
								QString TopName;
							};

							QVector<TracedIpClock> tracedClocks;
							// Changed: 16.12.2026 — Resolve instance IP_ID so only matching isPresent clock maps are traced.
							QString const ipId = ResolveInstanceIpId(instance, child, designOwner);
							QVector<IpClockKey> const keys = IpClockKeys(child, ipId);
							for (IpClockKey const& key : keys)
							{
								QSet<QString> visited;
								// Changed: 12.12.2026 — Log the clock key before tracing it to CMU_OUT.
								ALOGD(QStringLiteral("IP trace hier=%1 physical=%2 logical=%3 bus=%4")
									.arg(childHier, key.Physical, key.Logical, key.BusName));
								QString const topName = TraceIpClockToCmu(
									designHandler,
									projectLibraryHandler,
									tables.CmuOut,
									ancestors,
									design,
									designOwner,
									instanceHier,
									instance->getInstanceName(),
									key.BusName,
									key.Logical,
									visited);
								// Changed: 12.12.2026 — Log whether this physical clock reached a CMU_OUT name.
								ALOGD(QStringLiteral("IP result hier=%1 physical=%2 top=%3")
									.arg(childHier, key.Physical,
										topName.isEmpty() ? QStringLiteral("(none)") : topName));
								if (topName.isEmpty())
								{
									continue;
								}

								TracedIpClock traced;
								traced.Key = key;
								traced.TopName = topName;
								tracedClocks.append(traced);
							}

							QString id = childHier;
							id.replace(QLatin1Char('/'), QLatin1Char('_'));
							for (InstantiationSdcFile const& sdcFile : sdcFiles)
							{
								QVector<IpClockPair> clocks;
								for (TracedIpClock const& traced : tracedClocks)
								{
									// Changed: 16.12.2026 — IP_CLK_KEY is the CMU_OUT ipClkKey; pinRef when unset.
									QString ipClkKey = traced.TopName;
									for (OutputRow const& out : tables.CmuOut)
									{
										if (out.ClockName != traced.TopName)
										{
											continue;
										}

										ipClkKey = out.IpClkKey.isEmpty() ? traced.TopName : out.IpClkKey;
										break;
									}

									IpClockPair pair;
									pair.Key = ipClkKey;
									pair.TopName = traced.TopName;
									clocks.append(pair);
									ALOGD(QStringLiteral("IP key hier=%1 physical=%2 ipClkKey=%3 top=%4")
										.arg(childHier, traced.Key.Physical, pair.Key, pair.TopName));
								}

								IpInstRow row;
								row.Id = id;
								row.SdcFile = sdcFile.BaseName;
								row.Hier = childHier;
								row.Clocks = clocks;
								tables.IpInst.append(row);
							}
						}

						QStringList const hierViews = child->getHierViews();
						if (hierViews.isEmpty())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::Design const> const childDesign = DesignOf(
							designHandler,
							projectLibraryHandler,
							child->getHierRef(hierViews.first()));
						if (childDesign.isNull())
						{
							continue;
						}

						QString const childKey = childDesign->getVlnv().toString();
						bool cycling = design->getVlnv().toString() == childKey;
						if (!cycling)
						{
							for (HierFrame const& frame : ancestors)
							{
								if (!frame.Design.isNull() && frame.Design->getVlnv().toString() == childKey)
								{
									cycling = true;
									break;
								}
							}
						}

						if (cycling)
						{
							continue;
						}

						QVector<HierFrame> next = ancestors;
						HierFrame frame;
						frame.Design = design;
						frame.InstanceHier = instanceHier;
						frame.DesignOwner = designOwner;
						next.append(frame);
						CollectIpInstances(
							designHandler,
							projectLibraryHandler,
							childDesign,
							childHier,
							child,
							next,
							tables);
					}
				}

				//-----
				// Function: Local::PortBaseName()
				// Date: 12.12.2026
				// Drop a one-bit range and any remaining bracket suffix from a port name.
				//-----
				QString PortBaseName(QString const& name)
				{
					QString stripped = SingleBitRangeStripped(name.trimmed());
					int const bracket = stripped.indexOf(QLatin1Char('['));
					if (bracket > 0)
					{
						stripped = stripped.left(bracket);
					}

					return stripped;
				}

				//-----
				// Function: Local::IsTopIfBusType()
				// Date: 12.12.2026
				// True when the bus type is asicland:interface:top_if:1.0.
				//-----
				bool IsTopIfBusType(QSharedPointer<AL_IPXACTModels::BusInterface> const& bus)
				{
					if (bus.isNull())
					{
						return false;
					}

					VLNV const busType = bus->getBusType();
					return busType.getVendor() == QStringLiteral("asicland")
						&& busType.getLibrary() == QStringLiteral("interface")
						&& busType.getName() == QStringLiteral("top_if")
						&& busType.getVersion() == QStringLiteral("1.0");
				}

				//-----
				// Function: Local::BusMapsLogical()
				// Date: 12.12.2026
				// True when this bus maps the logical name.
				//-----
				bool BusMapsLogical(
					QSharedPointer<AL_IPXACTModels::BusInterface> const& bus,
					QString const& logicalName)
				{
					if (bus.isNull() || bus->getAbstractionTypes().isNull() || logicalName.isEmpty())
					{
						return false;
					}

					for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
						*bus->getAbstractionTypes())
					{
						if (abstraction.isNull() || abstraction->getPortMaps().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
						{
							if (!portMap.isNull()
								&& !portMap->getLogicalPort().isNull()
								&& portMap->getLogicalPort()->name_ == logicalName)
							{
								return true;
							}
						}
					}

					return false;
				}

				//-----
				// Function: Local::LogicalNameOfPhysical()
				// Date: 12.12.2026
				// Logical name mapped from one physical port on this bus.
				//-----
				QString LogicalNameOfPhysical(
					QSharedPointer<AL_IPXACTModels::BusInterface> const& bus,
					QString const& physicalName)
				{
					if (bus.isNull() || bus->getAbstractionTypes().isNull() || physicalName.isEmpty())
					{
						return QString();
					}

					QString const wanted = PortBaseName(physicalName);
					for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
						*bus->getAbstractionTypes())
					{
						if (abstraction.isNull() || abstraction->getPortMaps().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
						{
							if (portMap.isNull()
								|| portMap->getLogicalPort().isNull()
								|| portMap->getPhysicalPort().isNull())
							{
								continue;
							}

							if (PortBaseName(portMap->getPhysicalPort()->name_) == wanted)
							{
								return portMap->getLogicalPort()->name_;
							}
						}
					}

					return QString();
				}

				//-----
				// Function: Local::PhysicalPortsOfBus()
				// Date: 12.12.2026
				// Physical ports mapped on this bus, in map order, without duplicates.
				//-----
				QStringList PhysicalPortsOfBus(QSharedPointer<AL_IPXACTModels::BusInterface> const& bus)
				{
					QStringList names;
					if (bus.isNull() || bus->getAbstractionTypes().isNull())
					{
						return names;
					}

					for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
						*bus->getAbstractionTypes())
					{
						if (abstraction.isNull() || abstraction->getPortMaps().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
						{
							if (portMap.isNull() || portMap->getPhysicalPort().isNull())
							{
								continue;
							}

							QString const physical = PortBaseName(portMap->getPhysicalPort()->name_);
							if (!physical.isEmpty() && !names.contains(physical))
							{
								names.append(physical);
							}
						}
					}

					return names;
				}

				//-----
				// Function: Local::HasClockBus()
				// Date: 12.12.2026
				// True when the component has an asicland:if_clock:clock:1.0 bus.
				//-----
				bool HasClockBus(QSharedPointer<AL_IPXACTModels::Component const> const& component)
				{
					if (component.isNull() || component->getBusInterfaces().isNull())
					{
						return false;
					}

					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
					{
						if (IsClockBusType(bus))
						{
							return true;
						}
					}

					return false;
				}

				//-----
				// Function: Local::IsPadCell()
				// Date: 12.12.2026
				// True when the component has a core bus and a pad-side bus.
				//-----
				bool IsPadCell(QSharedPointer<AL_IPXACTModels::Component const> const& component)
				{
					if (component.isNull())
					{
						return false;
					}

					if (BusNamed(component, QStringLiteral("core")).isNull())
					{
						return false;
					}

					return !BusNamed(component, QStringLiteral("pad_in")).isNull()
						|| !BusNamed(component, QStringLiteral("pad_out")).isNull()
						|| !BusNamed(component, QStringLiteral("pad_inout")).isNull();
				}

				//-----
				// Function: Local::PadSidePhysical()
				// Date: 12.12.2026
				// First physical port mapped on a pad-side bus.
				//-----
				QString PadSidePhysical(QSharedPointer<AL_IPXACTModels::Component const> const& component)
				{
					QStringList const sides = {
						QStringLiteral("pad_in"),
						QStringLiteral("pad_out"),
						QStringLiteral("pad_inout")
					};
					for (QString const& side : sides)
					{
						QStringList const ports = PhysicalPortsOfBus(BusNamed(component, side));
						if (!ports.isEmpty())
						{
							return ports.first();
						}
					}

					return QString();
				}

				//-----
				// Function: Local::MappedOnCore()
				// Date: 12.12.2026
				// True when the physical port is mapped on the core bus.
				//-----
				bool MappedOnCore(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& physicalName)
				{
					return !LogicalNameOfPhysical(BusNamed(component, QStringLiteral("core")), physicalName).isEmpty();
				}

				//-----
				// Function: Local::TouchesInstanceBus()
				// Date: 12.12.2026
				// True when this interconnection names the instance and bus.
				//-----
				bool TouchesInstanceBus(
					QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection,
					QString const& instanceName,
					QString const& busName)
				{
					for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active : ActiveEndpoints(interconnection))
					{
						if (!active.isNull()
							&& active->getComponentReference() == instanceName
							&& active->getBusReference() == busName)
						{
							return true;
						}
					}

					return false;
				}

				//-----
				// Function: Local::LastHierSegment()
				// Date: 12.12.2026
				// Last instance name of a slash-separated path.
				//-----
				QString LastHierSegment(QString const& instanceHier)
				{
					int const slash = instanceHier.lastIndexOf(QLatin1Char('/'));
					if (slash < 0)
					{
						return instanceHier;
					}

					return instanceHier.mid(slash + 1);
				}

				//-----
				// Function: Local::ClkInNameOfPort()
				// Date: 12.12.2026
				// CLK_IN clock name whose get_ports object is this boundary port.
				//-----
				QString ClkInNameOfPort(QVector<ClkInRow> const& clocks, QString const& portName)
				{
					QString const wanted = PortBaseName(portName);
					if (wanted.isEmpty())
					{
						return QString();
					}

					for (ClkInRow const& row : clocks)
					{
						if (row.ObjectType.compare(QStringLiteral("get_ports"), Qt::CaseInsensitive) != 0)
						{
							continue;
						}

						if (PortBaseName(row.ObjectInstanceHier) == wanted)
						{
							return row.ClockName;
						}
					}

					return QString();
				}

				//-----
				// Function: Local::IsClkInName()
				// Date: 12.12.2026
				// True when the name is one generated CLK_IN clock name.
				//-----
				bool IsClkInName(QVector<ClkInRow> const& clocks, QString const& name)
				{
					if (name.isEmpty())
					{
						return false;
					}

					for (ClkInRow const& row : clocks)
					{
						if (row.ClockName == name)
						{
							return true;
						}
					}

					return false;
				}

				//-----
				// Function: Local::IndexOfText()
				// Date: 12.12.2026
				// Parse a stored source index. A bad index is -1.
				//-----
				int IndexOfText(QString const& text, int count)
				{
					bool ok = false;
					int const index = text.trimmed().toInt(&ok);
					if (!ok || index < 0 || index >= count)
					{
						return -1;
					}

					return index;
				}

				//! Component reached by one boundary IO signal. Added: 12.12.2026
				struct IoReceiver
				{
					QSharedPointer<AL_IPXACTModels::Component const> Component;
					QSharedPointer<AL_IPXACTModels::Design const> Design;
					QSharedPointer<AL_IPXACTModels::Component const> DesignOwner;
					QString InstanceHier;
					QString InstanceName;
					QString BusName;
					QString LogicalName;
					QVector<HierFrame> Ancestors;
				};

				//-----
				// Function: Local::BoundaryPortsOf()
				// Date: 12.12.2026
				// Walk one physical port back to chip boundary port names.
				//-----
				void BoundaryPortsOf(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QSharedPointer<AL_IPXACTModels::Component const> const& designOwner,
					QString const& instanceHier,
					QVector<HierFrame> const& ancestors,
					QString const& instanceName,
					QString const& physicalName,
					int depth,
					QSet<QString>& visited,
					QStringList& found)
				{
					if (design.isNull() || physicalName.isEmpty() || depth > 48)
					{
						return;
					}

					QString const visitKey = design->getVlnv().toString()
						+ QLatin1Char('|') + instanceName
						+ QLatin1Char('|') + PortBaseName(physicalName);
					if (visited.contains(visitKey))
					{
						return;
					}

					visited.insert(visitKey);
					QSharedPointer<AL_IPXACTModels::Component const> const component =
						ComponentOfInstance(designHandler, projectLibraryHandler, design, instanceName);
					if (component.isNull())
					{
						return;
					}

					if (IsPadCell(component) && MappedOnCore(component, physicalName))
					{
						QString const padSide = PadSidePhysical(component);
						if (!padSide.isEmpty() && padSide != PortBaseName(physicalName))
						{
							BoundaryPortsOf(
								designHandler,
								projectLibraryHandler,
								design,
								designOwner,
								instanceHier,
								ancestors,
								instanceName,
								padSide,
								depth + 1,
								visited,
								found);
							return;
						}
					}

					if (component->getBusInterfaces().isNull() || design->getInterconnections().isNull())
					{
						return;
					}

					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
					{
						if (bus.isNull())
						{
							continue;
						}

						QString const logicalName = LogicalNameOfPhysical(bus, physicalName);
						if (logicalName.isEmpty())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
							*design->getInterconnections())
						{
							if (interconnection.isNull()
								|| !TouchesInstanceBus(interconnection, instanceName, bus->name()))
							{
								continue;
							}

							for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& other :
								ActiveEndpoints(interconnection))
							{
								if (other.isNull()
									|| (other->getComponentReference() == instanceName
										&& other->getBusReference() == bus->name()))
								{
									continue;
								}

								QSharedPointer<AL_IPXACTModels::Component const> const otherComponent =
									ComponentOfInstance(
										designHandler,
										projectLibraryHandler,
										design,
										other->getComponentReference());
								QString const otherPhysical = PhysicalNameOfLogical(
									BusNamed(otherComponent, other->getBusReference()),
									logicalName);
								if (otherPhysical.isEmpty())
								{
									continue;
								}

								BoundaryPortsOf(
									designHandler,
									projectLibraryHandler,
									design,
									designOwner,
									instanceHier,
									ancestors,
									other->getComponentReference(),
									otherPhysical,
									depth + 1,
									visited,
									found);
							}

							if (interconnection->getHierInterfaces().isNull())
							{
								continue;
							}

							for (QSharedPointer<AL_IPXACTModels::HierInterface> const& hier :
								*interconnection->getHierInterfaces())
							{
								if (hier.isNull())
								{
									continue;
								}

								QString const parentPhysical = PhysicalNameOfLogical(
									BusNamed(designOwner, hier->getBusReference()),
									logicalName);
								if (parentPhysical.isEmpty())
								{
									continue;
								}

								if (ancestors.isEmpty())
								{
									QString const boundary = PortBaseName(parentPhysical);
									if (!boundary.isEmpty() && !found.contains(boundary))
									{
										found.append(boundary);
									}
									continue;
								}

								HierFrame const& parent = ancestors.last();
								QVector<HierFrame> parentAncestors = ancestors;
								parentAncestors.removeLast();
								BoundaryPortsOf(
									designHandler,
									projectLibraryHandler,
									parent.Design,
									parent.DesignOwner,
									parent.InstanceHier,
									parentAncestors,
									LastHierSegment(instanceHier),
									parentPhysical,
									depth + 1,
									visited,
									found);
							}
						}
					}
				}

				//-----
				// Function: Local::PreferredPadLogical()
				// Date: 12.12.2026
				// Data logical name of a pad bus. Drive-strength and pull names are skipped.
				//-----
				QString PreferredPadLogical(QSharedPointer<AL_IPXACTModels::BusInterface> const& bus)
				{
					if (bus.isNull() || bus->getAbstractionTypes().isNull())
					{
						return QString();
					}

					QStringList names;
					for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
						*bus->getAbstractionTypes())
					{
						if (abstraction.isNull() || abstraction->getPortMaps().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
						{
							if (portMap.isNull() || portMap->getLogicalPort().isNull())
							{
								continue;
							}

							QString const logical = portMap->getLogicalPort()->name_;
							if (logical.isEmpty()
								|| logical == QStringLiteral("DS")
								|| logical == QStringLiteral("PUE")
								|| logical == QStringLiteral("PDE")
								|| names.contains(logical))
							{
								continue;
							}

							names.append(logical);
						}
					}

					QStringList const preferred = {
						QStringLiteral("O"),
						QStringLiteral("I"),
						QStringLiteral("OE")
					};
					for (QString const& role : preferred)
					{
						if (names.contains(role))
						{
							return role;
						}
					}

					if (names.isEmpty())
					{
						return QString();
					}

					return names.first();
				}

				//-----
				// Function: Local::WalkIo()
				// Date: 12.12.2026
				// Follow one IO signal through pads and hierarchy to the component that receives it.
				//-----
				void WalkIo(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QSharedPointer<AL_IPXACTModels::Component const> const& designOwner,
					QString const& instanceHier,
					QVector<HierFrame> const& ancestors,
					QString const& instanceName,
					QString const& busName,
					QString const& logicalName,
					int depth,
					bool descend,
					QSet<QString>& visited,
					QVector<IoReceiver>& receivers)
				{
					if (design.isNull() || instanceName.isEmpty() || busName.isEmpty() || depth > 48)
					{
						return;
					}

					QString const visitKey = design->getVlnv().toString()
						+ QLatin1Char('|') + instanceName
						+ QLatin1Char('|') + busName
						+ QLatin1Char('|') + logicalName;
					if (visited.contains(visitKey))
					{
						return;
					}

					visited.insert(visitKey);
					QSharedPointer<AL_IPXACTModels::Component const> const component =
						ComponentOfInstance(designHandler, projectLibraryHandler, design, instanceName);
					if (component.isNull())
					{
						return;
					}

					ALOGD(QStringLiteral("IO walk hier=%1 instance=%2 bus=%3 logical=%4")
						.arg(instanceHier, instanceName, busName, logicalName));

					if (descend && !component->getHierViews().isEmpty())
					{
						QSharedPointer<AL_IPXACTModels::Design const> const childDesign = DesignOf(
							designHandler,
							projectLibraryHandler,
							component->getHierRef(component->getHierViews().first()));
						if (childDesign.isNull() || childDesign->getInterconnections().isNull())
						{
							return;
						}

						QVector<HierFrame> next = ancestors;
						HierFrame frame;
						frame.Design = design;
						frame.InstanceHier = instanceHier;
						frame.DesignOwner = designOwner;
						next.append(frame);
						QString const childHier = PrefixedHier(instanceHier, instanceName);
						for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
							*childDesign->getInterconnections())
						{
							if (interconnection.isNull() || interconnection->getHierInterfaces().isNull())
							{
								continue;
							}

							bool enters = false;
							for (QSharedPointer<AL_IPXACTModels::HierInterface> const& hier :
								*interconnection->getHierInterfaces())
							{
								if (!hier.isNull() && hier->getBusReference() == busName)
								{
									enters = true;
									break;
								}
							}

							if (!enters)
							{
								continue;
							}

							for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active :
								ActiveEndpoints(interconnection))
							{
								if (active.isNull())
								{
									continue;
								}

								if (!logicalName.isEmpty())
								{
									QSharedPointer<AL_IPXACTModels::Component const> const child =
										ComponentOfInstance(
											designHandler,
											projectLibraryHandler,
											childDesign,
											active->getComponentReference());
									if (!BusMapsLogical(BusNamed(child, active->getBusReference()), logicalName))
									{
										continue;
									}
								}

								WalkIo(
									designHandler,
									projectLibraryHandler,
									childDesign,
									component,
									childHier,
									next,
									active->getComponentReference(),
									active->getBusReference(),
									logicalName,
									depth + 1,
									true,
									visited,
									receivers);
							}
						}

						return;
					}

					if (IsPadCell(component) && busName != QStringLiteral("core"))
					{
						if (design->getInterconnections().isNull())
						{
							return;
						}

						for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
							*design->getInterconnections())
						{
							if (interconnection.isNull()
								|| !TouchesInstanceBus(interconnection, instanceName, QStringLiteral("core")))
							{
								continue;
							}

							for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& other :
								ActiveEndpoints(interconnection))
							{
								if (other.isNull() || other->getComponentReference() == instanceName)
								{
									continue;
								}

								WalkIo(
									designHandler,
									projectLibraryHandler,
									design,
									designOwner,
									instanceHier,
									ancestors,
									other->getComponentReference(),
									other->getBusReference(),
									logicalName,
									depth + 1,
									true,
									visited,
									receivers);
							}
						}

						return;
					}

					if (descend && HasClockBus(component))
					{
						IoReceiver receiver;
						receiver.Component = component;
						receiver.Design = design;
						receiver.DesignOwner = designOwner;
						receiver.InstanceHier = instanceHier;
						receiver.InstanceName = instanceName;
						receiver.BusName = busName;
						receiver.LogicalName = logicalName;
						receiver.Ancestors = ancestors;
						receivers.append(receiver);
						return;
					}

					if (design->getInterconnections().isNull())
					{
						return;
					}

					for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
						*design->getInterconnections())
					{
						if (interconnection.isNull()
							|| !TouchesInstanceBus(interconnection, instanceName, busName))
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& other :
							ActiveEndpoints(interconnection))
						{
							if (other.isNull()
								|| (other->getComponentReference() == instanceName
									&& other->getBusReference() == busName))
							{
								continue;
							}

							WalkIo(
								designHandler,
								projectLibraryHandler,
								design,
								designOwner,
								instanceHier,
								ancestors,
								other->getComponentReference(),
								other->getBusReference(),
								logicalName,
								depth + 1,
								true,
								visited,
								receivers);
						}

						if (interconnection->getHierInterfaces().isNull()
							|| interconnection->getHierInterfaces()->isEmpty()
							|| ancestors.isEmpty())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::HierInterface> const& hier :
							*interconnection->getHierInterfaces())
						{
							if (hier.isNull())
							{
								continue;
							}

							HierFrame const& parent = ancestors.last();
							QVector<HierFrame> parentAncestors = ancestors;
							parentAncestors.removeLast();
							WalkIo(
								designHandler,
								projectLibraryHandler,
								parent.Design,
								parent.DesignOwner,
								parent.InstanceHier,
								parentAncestors,
								LastHierSegment(instanceHier),
								hier->getBusReference(),
								logicalName,
								depth + 1,
								false,
								visited,
								receivers);
						}
					}

					QSharedPointer<AL_IPXACTModels::BusInterface> const currentBus = BusNamed(component, busName);
					QString const role = PreferredPadLogical(currentBus);
					if (!role.isEmpty() && !component->getBusInterfaces().isNull())
					{
						QString const hoppedLogical = busName + QLatin1Char('_') + role;
						for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
						{
							if (bus.isNull() || bus->name() == busName || !BusMapsLogical(bus, hoppedLogical))
							{
								continue;
							}

							WalkIo(
								designHandler,
								projectLibraryHandler,
								design,
								designOwner,
								instanceHier,
								ancestors,
								instanceName,
								bus->name(),
								hoppedLogical,
								depth + 1,
								true,
								visited,
								receivers);
						}
					}

					QString const sharedPhysical = PhysicalNameOfLogical(currentBus, role);
					if (sharedPhysical.isEmpty() || component->getBusInterfaces().isNull())
					{
						return;
					}

					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
					{
						if (bus.isNull() || bus->name() == busName)
						{
							continue;
						}

						if (LogicalNameOfPhysical(bus, sharedPhysical).isEmpty())
						{
							continue;
						}

						WalkIo(
							designHandler,
							projectLibraryHandler,
							design,
							designOwner,
							instanceHier,
							ancestors,
							instanceName,
							bus->name(),
							logicalName,
							depth + 1,
							true,
							visited,
							receivers);
					}
				}

				//-----
				// Function: Local::ResolveClockToClkIn()
				// Date: 12.12.2026
				// Follow a CMU_OUT name through source indexes until a CLK_IN name.
				//-----
				QString ResolveClockToClkIn(TopSdcTables const& tables, QString const& clockName, int depth)
				{
					if (clockName.isEmpty() || depth > 16)
					{
						return QString();
					}

					if (IsClkInName(tables.ClkIn, clockName))
					{
						return clockName;
					}

					for (OutputRow const& row : tables.CmuOut)
					{
						if (row.ClockName != clockName)
						{
							continue;
						}

						int const sourceIndex = IndexOfText(row.SourceIdx, tables.CmuOutSrc.size());
						if (sourceIndex < 0)
						{
							return QString();
						}

						QString const sourceName = tables.CmuOutSrc.at(sourceIndex).ClockName;
						if (IsClkInName(tables.ClkIn, sourceName))
						{
							return sourceName;
						}

						for (DividerRow const& divider : tables.CmuDiv)
						{
							if (divider.ClockName != sourceName)
							{
								continue;
							}

							int const dividerIndex = IndexOfText(divider.SourceIdx, tables.CmuDivSrc.size());
							if (dividerIndex < 0)
							{
								return QString();
							}

							QString const dividerSource = tables.CmuDivSrc.at(dividerIndex).ClockName;
							if (IsClkInName(tables.ClkIn, dividerSource))
							{
								return dividerSource;
							}

							return ResolveClockToClkIn(tables, dividerSource, depth + 1);
						}

						return ResolveClockToClkIn(tables, sourceName, depth + 1);
					}

					for (DividerRow const& divider : tables.CmuDiv)
					{
						if (divider.ClockName != clockName)
						{
							continue;
						}

						int const dividerIndex = IndexOfText(divider.SourceIdx, tables.CmuDivSrc.size());
						if (dividerIndex < 0)
						{
							return QString();
						}

						QString const dividerSource = tables.CmuDivSrc.at(dividerIndex).ClockName;
						if (IsClkInName(tables.ClkIn, dividerSource))
						{
							return dividerSource;
						}

						return ResolveClockToClkIn(tables, dividerSource, depth + 1);
					}

					return QString();
				}

				//-----
				// Function: Local::DividerSourceClkIn()
				// Date: 12.12.2026
				// First CMU_DIV_SRC clock name that is also a CLK_IN name.
				//-----
				QString DividerSourceClkIn(TopSdcTables const& tables)
				{
					for (SourceRow const& row : tables.CmuDivSrc)
					{
						if (IsClkInName(tables.ClkIn, row.ClockName))
						{
							return row.ClockName;
						}
					}

					return QString();
				}

				//-----
				// Function: Local::TraceIoBaseClock()
				// Date: 12.12.2026
				// Base clock of one top_if port. The result is a CLK_IN name, or empty.
				//-----
				QString TraceIoBaseClock(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& busName,
					QString const& portName,
					TopSdcTables const& tables)
				{
					QString const direct = ClkInNameOfPort(tables.ClkIn, portName);
					if (!direct.isEmpty())
					{
						return direct;
					}

					QVector<IoReceiver> receivers;
					if (!design.isNull() && !design->getInterconnections().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::Interconnection> const& interconnection :
							*design->getInterconnections())
						{
							if (interconnection.isNull() || interconnection->getHierInterfaces().isNull())
							{
								continue;
							}

							bool enters = false;
							for (QSharedPointer<AL_IPXACTModels::HierInterface> const& hier :
								*interconnection->getHierInterfaces())
							{
								if (!hier.isNull() && hier->getBusReference() == busName)
								{
									enters = true;
									break;
								}
							}

							if (!enters)
							{
								continue;
							}

							QSet<QString> visited;
							for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active :
								ActiveEndpoints(interconnection))
							{
								if (active.isNull())
								{
									continue;
								}

								WalkIo(
									designHandler,
									projectLibraryHandler,
									design,
									component,
									QString(),
									QVector<HierFrame>(),
									active->getComponentReference(),
									active->getBusReference(),
									QString(),
									0,
									true,
									visited,
									receivers);
							}
						}
					}

					for (IoReceiver const& receiver : receivers)
					{
						QSharedPointer<AL_IPXACTModels::BusInterface> const bus =
							BusNamed(receiver.Component, receiver.BusName);
						QStringList const ports = PhysicalPortsOfBus(bus);
						for (QString const& physical : ports)
						{
							QSet<QString> visited;
							QStringList boundaries;
							BoundaryPortsOf(
								designHandler,
								projectLibraryHandler,
								receiver.Design,
								receiver.DesignOwner,
								receiver.InstanceHier,
								receiver.Ancestors,
								receiver.InstanceName,
								physical,
								0,
								visited,
								boundaries);
							for (QString const& boundary : boundaries)
							{
								if (boundary == portName)
								{
									continue;
								}

								QString const companion = ClkInNameOfPort(tables.ClkIn, boundary);
								if (!companion.isEmpty())
								{
									ALOGD(QStringLiteral("IO companion port=%1 boundary=%2 clock=%3")
										.arg(portName, boundary, companion));
									return companion;
								}
							}
						}
					}

					if (!receivers.isEmpty())
					{
						for (IoReceiver const& receiver : receivers)
						{
							QVector<IpClockKey> const keys = IpClockKeys(receiver.Component);
							for (IpClockKey const& key : keys)
							{
								QSet<QString> visited;
								QString const topName = TraceIpClockToCmu(
									designHandler,
									projectLibraryHandler,
									tables.CmuOut,
									receiver.Ancestors,
									receiver.Design,
									receiver.DesignOwner,
									receiver.InstanceHier,
									receiver.InstanceName,
									key.BusName,
									key.Logical,
									visited);
								QString const resolved = ResolveClockToClkIn(tables, topName, 0);
								if (!resolved.isEmpty())
								{
									ALOGD(QStringLiteral("IO clock port=%1 top=%2 clock=%3")
										.arg(portName, topName, resolved));
									return resolved;
								}
							}
						}

						ALOGD(QStringLiteral("IO clock miss port=%1 receivers=%2")
							.arg(portName, QString::number(receivers.size())));
						return QString();
					}

					QString const fallback = DividerSourceClkIn(tables);
					if (!fallback.isEmpty())
					{
						ALOGD(QStringLiteral("IO fallback port=%1 clock=%2").arg(portName, fallback));
						return fallback;
					}

					ALOGD(QStringLiteral("IO miss port=%1 no clocked receiver").arg(portName));
					return QString();
				}

				//-----
				// Function: Local::CollectIoInfo()
				// Date: 12.12.2026
				// Collect top_if physical ports. An inout port becomes an in row and an out row.
				//-----
				void CollectIoInfo(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					TopSdcTables& tables)
				{
					if (component.isNull() || component->getBusInterfaces().isNull())
					{
						return;
					}

					QSet<QString> seen;
					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
					{
						if (!IsTopIfBusType(bus) || bus->getAbstractionTypes().isNull())
						{
							continue;
						}

						for (QSharedPointer<AL_IPXACTModels::AbstractionType> const& abstraction :
							*bus->getAbstractionTypes())
						{
							if (abstraction.isNull() || abstraction->getPortMaps().isNull())
							{
								continue;
							}

							for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *abstraction->getPortMaps())
							{
								if (portMap.isNull() || portMap->getPhysicalPort().isNull())
								{
									continue;
								}

								QString const portName = PortBaseName(portMap->getPhysicalPort()->name_);
								if (portName.isEmpty() || seen.contains(portName))
								{
									continue;
								}

								QSharedPointer<AL_IPXACTModels::Port> port = component->getPort(portName);
								if (port.isNull())
								{
									port = component->getPort(portMap->getPhysicalPort()->name_);
								}

								if (port.isNull())
								{
									continue;
								}

								seen.insert(portName);
								QStringList directions;
								AL_IPXACTModels::DirectionTypes::Direction const direction = port->getDirection();
								if (direction == AL_IPXACTModels::DirectionTypes::IN)
								{
									directions.append(QStringLiteral("in"));
								}
								else if (direction == AL_IPXACTModels::DirectionTypes::OUT)
								{
									directions.append(QStringLiteral("out"));
								}
								else if (direction == AL_IPXACTModels::DirectionTypes::INOUT)
								{
									directions.append(QStringLiteral("in"));
									directions.append(QStringLiteral("out"));
								}
								else
								{
									continue;
								}

								QString const baseClock = TraceIoBaseClock(
									designHandler,
									projectLibraryHandler,
									design,
									component,
									bus->name(),
									portName,
									tables);
								ALOGD(QStringLiteral("IO port=%1 bus=%2 clock=%3")
									.arg(portName, bus->name(), baseClock));
								for (QString const& directionName : directions)
								{
									IoRow row;
									row.Direction = directionName;
									row.Port = portName;
									row.BaseClock = baseClock;
									tables.IoInfo.append(row);
								}
							}
						}
					}
				}

				//-----
				// Function: Local::StoredPinPath()
				// Date: 12.12.2026
				// Stored objectInstanceHier, or componentRef/physicalPort when that path is empty.
				//-----
				QString StoredPinPath(AL_IPXACTModels::GenericVendorExtension const* item)
				{
					QString const stored = AttributeText(item, QStringLiteral("objectInstanceHier"));
					if (!stored.isEmpty())
					{
						return stored;
					}

					QString const physicalPort = AttributeText(item, QStringLiteral("physicalPort"));
					if (physicalPort.isEmpty())
					{
						return QString();
					}

					QString const componentRef = AttributeText(item, QStringLiteral("componentRef"));
					if (componentRef.isEmpty() || componentRef == QStringLiteral("@top"))
					{
						return physicalPort;
					}

					return componentRef + QLatin1Char('/') + physicalPort;
				}

				//-----
				// Function: Local::CollectMarkedPins()
				// Date: 12.12.2026
				// Reads user-marked RST_SYNC_FF_OBJ and IDEAL_NET_OBJ rows. Does not search SYNC_2FF instances.
				// The same design VLNV on another instance path is collected again. A design already on this path is not entered.
				//-----
				void CollectMarkedPins(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& instanceHier,
					QVector<HierFrame> const& ancestors,
					TopSdcTables& tables)
				{
					if (design.isNull())
					{
						return;
					}

					AL_IPXACTModels::GenericVendorExtension* const sdc = FindSdc(design).data();
					AL_IPXACTModels::GenericVendorExtension* const rstList =
						FindList(sdc, QStringLiteral("RST_SYNC_FF_OBJ"));
					if (rstList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : rstList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							QString const stored = StoredPinPath(child);
							if (stored.isEmpty())
							{
								continue;
							}

							QString const path = PrefixedHier(instanceHier, stored);
							if (path.isEmpty())
							{
								continue;
							}

							tables.RstSync.append(path);
						}
					}

					AL_IPXACTModels::GenericVendorExtension* const idealList =
						FindList(sdc, QStringLiteral("IDEAL_NET_OBJ"));
					if (idealList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : idealList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							QString const objectType = AttributeText(child, QStringLiteral("objectType"));
							QString const stored = StoredPinPath(child);
							if (objectType.isEmpty() || stored.isEmpty())
							{
								continue;
							}

							QString const path = PrefixedHier(instanceHier, stored);
							if (path.isEmpty())
							{
								continue;
							}

							TopSdcTables::IdealNetRow row;
							row.ObjectType = objectType;
							row.ObjectInstanceHier = path;
							tables.IdealNet.append(row);
						}
					}

					if (design->getComponentInstances().isNull())
					{
						return;
					}

					for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance :
						*design->getComponentInstances())
					{
						if (instance.isNull() || instance->getComponentRef().isNull())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::Component const> const child =
							ModelOf(designHandler, projectLibraryHandler, *instance->getComponentRef())
								.dynamicCast<AL_IPXACTModels::Component const>();
						if (child.isNull())
						{
							continue;
						}

						QStringList const hierViews = child->getHierViews();
						if (hierViews.isEmpty())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::Design const> const childDesign = DesignOf(
							designHandler,
							projectLibraryHandler,
							child->getHierRef(hierViews.first()));
						if (childDesign.isNull())
						{
							continue;
						}

						QString const childKey = childDesign->getVlnv().toString();
						bool cycling = design->getVlnv().toString() == childKey;
						if (!cycling)
						{
							for (HierFrame const& frame : ancestors)
							{
								if (!frame.Design.isNull() && frame.Design->getVlnv().toString() == childKey)
								{
									cycling = true;
									break;
								}
							}
						}

						if (cycling)
						{
							continue;
						}

						QVector<HierFrame> next = ancestors;
						HierFrame frame;
						frame.Design = design;
						frame.InstanceHier = instanceHier;
						next.append(frame);
						CollectMarkedPins(
							designHandler,
							projectLibraryHandler,
							childDesign,
							PrefixedHier(instanceHier, instance->getInstanceName()),
							next,
							tables);
					}
				}

				//-----
				// Function: Local::ParentPathOf()
			// Date: 14.12.2026
			// Parent instance path before componentRef in a TOP-root pin path.
			//-----
				QString ParentPathOf(QString const& pinPath, QString const& instanceName)
				{
					if (pinPath.isEmpty() || instanceName.isEmpty() || instanceName == QStringLiteral("@top"))
					{
						return QString();
					}

					QString const marker = QLatin1Char('/') + instanceName + QLatin1Char('/');
					int const at = pinPath.lastIndexOf(marker);
					if (at >= 0)
					{
						return pinPath.left(at);
					}

					if (pinPath.startsWith(instanceName + QLatin1Char('/')))
					{
						return QString();
					}

					return QString();
				}

				//-----
				// Function: Local::DesignAtPath()
				// Date: 14.12.2026
				// Walks instance names from the chip design to the design at that path.
				//-----
				QSharedPointer<AL_IPXACTModels::Design const> DesignAtPath(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& path)
				{
					if (design.isNull())
					{
						return QSharedPointer<AL_IPXACTModels::Design const>();
					}

					if (path.isEmpty())
					{
						return design;
					}

					QSharedPointer<AL_IPXACTModels::Design const> current = design;
					QStringList const segments = path.split(QLatin1Char('/'), Qt::SkipEmptyParts);
					for (QString const& segment : segments)
					{
						if (current.isNull() || current->getComponentInstances().isNull())
						{
							return QSharedPointer<AL_IPXACTModels::Design const>();
						}

						QSharedPointer<AL_IPXACTModels::ComponentInstance> found;
						for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance :
							*current->getComponentInstances())
						{
							if (!instance.isNull() && instance->getInstanceName() == segment)
							{
								found = instance;
								break;
							}
						}

						if (found.isNull() || found->getComponentRef().isNull())
						{
							return QSharedPointer<AL_IPXACTModels::Design const>();
						}

						QSharedPointer<AL_IPXACTModels::Component const> const component =
							ModelOf(designHandler, projectLibraryHandler, *found->getComponentRef())
								.dynamicCast<AL_IPXACTModels::Component const>();
						if (component.isNull())
						{
							return QSharedPointer<AL_IPXACTModels::Design const>();
						}

						QStringList const hierViews = component->getHierViews();
						if (hierViews.isEmpty())
						{
							return QSharedPointer<AL_IPXACTModels::Design const>();
						}

						current = DesignOf(
							designHandler, projectLibraryHandler, component->getHierRef(hierViews.first()));
					}

					return current;
				}

				//-----
				// Function: Local::BindCmuOutDesigns()
				// Date: 14.12.2026
				// Points each CMU_OUT row at the design that contains componentRef.
				// A missing design keeps the stored sourceIdx.
				//-----
				void BindCmuOutDesigns(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& chipDesign,
					TopSdcTables& tables)
				{
					for (OutputRow& row : tables.CmuOut)
					{
						if (row.InstanceName.isEmpty() || row.InstanceName == QStringLiteral("@top"))
						{
							row.Design = chipDesign;
							row.InstanceHier.clear();
							continue;
						}

						QString const parentPath = ParentPathOf(row.ObjectInstanceHier, row.InstanceName);
						QSharedPointer<AL_IPXACTModels::Design const> const owner = DesignAtPath(
							designHandler, projectLibraryHandler, chipDesign, parentPath);
						if (owner.isNull())
						{
							continue;
						}

						row.Design = owner;
						row.InstanceHier = parentPath;
					}
				}

				//-----
				// Function: Local::CollectStoredIoInfo()
				// Date: 14.12.2026
				// Reads awm:IO_INFO from the TOP design. Missing delays use 0.0 and 5.0.
				//-----
				void CollectStoredIoInfo(
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					TopSdcTables& tables)
				{
					if (design.isNull())
					{
						return;
					}

					AL_IPXACTModels::GenericVendorExtension* const sdc = FindSdc(design).data();
					AL_IPXACTModels::GenericVendorExtension* const ioList =
						FindList(sdc, QStringLiteral("IO_INFO"));
					if (ioList == nullptr)
					{
						return;
					}

					for (AL_IPXACTModels::GenericVendorExtension* child : ioList->getChildExtensions())
					{
						if (!IsNamed(child, QStringLiteral("item")))
						{
							continue;
						}

						IoRow row;
						row.Direction = AttributeText(child, QStringLiteral("direction"));
						// Stored physicalPort is already a TOP-root path. A one-bit range is the plain port name.
						row.Port = SingleBitRangeStripped(AttributeText(child, QStringLiteral("physicalPort")));
						row.BaseClock = AttributeText(child, QStringLiteral("baseClock"));
						row.MinDelay = AttributeText(child, QStringLiteral("minDelay"));
						row.MaxDelay = AttributeText(child, QStringLiteral("maxDelay"));
						row.ExtraOpt = AttributeText(child, QStringLiteral("extraOpt"));
						if (row.Direction.isEmpty() || row.Port.isEmpty())
						{
							continue;
						}

						if (row.MinDelay.isEmpty())
						{
							row.MinDelay = QStringLiteral("0.0");
						}
						if (row.MaxDelay.isEmpty())
						{
							row.MaxDelay = QStringLiteral("5.0");
						}

						tables.IoInfo.append(row);
					}
				}

				//-----
				// Function: Local::CollectMarkedPinsOnDesign()
				// Date: 14.12.2026
				// Reads RST_SYNC_FF_OBJ and IDEAL_NET_OBJ from one design. Stored paths are already TOP-root paths.
				//-----
				void CollectMarkedPinsOnDesign(
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					TopSdcTables& tables)
				{
					if (design.isNull())
					{
						return;
					}

					AL_IPXACTModels::GenericVendorExtension* const sdc = FindSdc(design).data();
					AL_IPXACTModels::GenericVendorExtension* const rstList =
						FindList(sdc, QStringLiteral("RST_SYNC_FF_OBJ"));
					if (rstList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : rstList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							QString const stored = StoredPinPath(child);
							if (stored.isEmpty())
							{
								continue;
							}

							QString const path = PrefixedHier(QString(), stored);
							if (path.isEmpty())
							{
								continue;
							}

							tables.RstSync.append(path);
						}
					}

					AL_IPXACTModels::GenericVendorExtension* const idealList =
						FindList(sdc, QStringLiteral("IDEAL_NET_OBJ"));
					if (idealList != nullptr)
					{
						for (AL_IPXACTModels::GenericVendorExtension* child : idealList->getChildExtensions())
						{
							if (!IsNamed(child, QStringLiteral("item")))
							{
								continue;
							}

							QString const objectType = AttributeText(child, QStringLiteral("objectType"));
							QString const stored = StoredPinPath(child);
							if (objectType.isEmpty() || stored.isEmpty())
							{
								continue;
							}

							QString const path = PrefixedHier(QString(), stored);
							if (path.isEmpty())
							{
								continue;
							}

							TopSdcTables::IdealNetRow row;
							row.ObjectType = objectType;
							row.ObjectInstanceHier = path;
							tables.IdealNet.append(row);
						}
					}
				}
			}
		}

		//-----
		// Function: Sdc::Sdc()
		// Date: 10.12.2026
		// Stores the design handler. The design file is not written here.
		//-----
		Sdc::Sdc(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
			: _ProjectDesignHandler(projectDesignHandler)
		{
		}

		//-----
		// Function: Sdc::FindDesign()
		// Date: 10.12.2026
		// Scans design documents for the component-instance pointer.
		//-----
		QSharedPointer<AL_IPXACTModels::Design> Sdc::FindDesign(
			AL_IPXACTModels::ComponentInstance* componentInstance) const
		{
			if (componentInstance == nullptr || _ProjectDesignHandler.isNull())
			{
				return QSharedPointer<AL_IPXACTModels::Design>();
			}

			for (VLNV const& vlnv : _ProjectDesignHandler->getAllVLNVs())
			{
				if (_ProjectDesignHandler->getDocumentType(vlnv) != VLNV::DESIGN)
				{
					continue;
				}

				QSharedPointer<AL_IPXACTModels::Design> design =
					_ProjectDesignHandler->getModel(vlnv).dynamicCast<AL_IPXACTModels::Design>();
				if (design.isNull() || design->getComponentInstances().isNull())
				{
					continue;
				}

				for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance :
					*design->getComponentInstances())
				{
					if (instance.data() == componentInstance)
					{
						return design;
					}
				}
			}

			return QSharedPointer<AL_IPXACTModels::Design>();
		}

		//-----
		// Function: Sdc::FindSdcDesign()
		// Date: 14.12.2026
		// Returns the TOP design that stores awm:sdc for the clicked design.
		//-----
		QSharedPointer<AL_IPXACTModels::Design> Sdc::FindSdcDesign(
			QSharedPointer<AL_IPXACTModels::Design> const& design) const
		{
			return Local::FindSdcDesign(_ProjectDesignHandler, design);
		}

		//-----
		// Function: Sdc::CopySdc()
		// Date: 14.12.2026
		// Replaces the target awm:sdc with a clone of the source awm:sdc.
		//-----
		void Sdc::CopySdc(
			QSharedPointer<AL_IPXACTModels::Design> const& source,
			QSharedPointer<AL_IPXACTModels::Design> const& target) const
		{
			if (source.isNull()
				|| target.isNull()
				|| source.data() == target.data()
				|| source->getVendorExtensions().isNull()
				|| target->getVendorExtensions().isNull()
				|| Local::FindSdc(source).isNull())
			{
				return;
			}

			QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::VendorExtension>>> const targetExtensions =
				target->getVendorExtensions();
			for (int index = targetExtensions->size() - 1; index >= 0; --index)
			{
				QSharedPointer<AL_IPXACTModels::GenericVendorExtension> const generic =
					targetExtensions->at(index).dynamicCast<AL_IPXACTModels::GenericVendorExtension>();
				if (Local::FindSdc(target).isNull())
				{
					break;
				}

				if (!generic.isNull() && generic == Local::FindSdc(target))
				{
					targetExtensions->removeAt(index);
					break;
				}
			}

			QSharedPointer<AL_IPXACTModels::GenericVendorExtension> const sourceSdc = Local::FindSdc(source);
			if (sourceSdc.isNull())
			{
				return;
			}

			targetExtensions->append(QSharedPointer<AL_IPXACTModels::GenericVendorExtension>(sourceSdc->clone()));
		}

		//-----
		// Function: Sdc::ApplyPortMap()
		// Changed: 14.12.2026 — Write the TOP design. Store TOP-root paths, clockName pinRef, and no clockPin id.
		// Changed: 12.12.2026 — Store RST_SYNC_FF_OBJ and IDEAL_NET_OBJ even when the clock name is empty.
		// Changed: 11.12.2026 — Write one awm:clockPin and store pinRef on each item.
		// Date: 10.12.2026
		// Writes complete SDC rows into awm:sdc. Null and empty rows are skipped.
		//-----
		bool Sdc::ApplyPortMap(
			QSharedPointer<AL_IPXACTModels::Design> const& design,
			AL_IPXACTModels::ComponentInstance* componentInstance,
			QSharedPointer<XmlPin::FacadeOnePhysicalPin> const& facade) const
		{
			// Changed: 14.12.2026 — awm:sdc lives on the TOP design, not on the clicked child design.
			QSharedPointer<AL_IPXACTModels::Design> const topDesign = Local::FindSdcDesign(_ProjectDesignHandler, design);
			if (design.isNull() || topDesign.isNull() || facade.isNull() || topDesign->getVendorExtensions().isNull())
			{
				return false;
			}

			QSharedPointer<XmlPin::ClockPin> const clockPin = facade->GetClockPin();
			// Changed: 12.12.2026 — A marked reset pin is stored without a clock name.
			bool const hasClockName = !clockPin.isNull() && !clockPin->GetClockName().trimmed().isEmpty();
			QSharedPointer<XmlPin::RstSyncFfObj> const rstSync = facade->GetRstSyncFfObj();
			QSharedPointer<XmlPin::IdealNetObj> const idealNet = facade->GetIdealNetObj();
			if (!hasClockName && rstSync.isNull() && idealNet.isNull())
			{
				return false;
			}

			QString const componentRef = Local::ComponentRef(componentInstance);
			bool changed = false;
			QSharedPointer<AL_IPXACTModels::GenericVendorExtension> sdc;

			auto ensureSdc = [&]()
			{
				if (sdc.isNull())
				{
					sdc = Local::EnsureSdc(topDesign);
				}
				return sdc.data();
			};

			// Changed: 14.12.2026 — The pin path is the TOP-root physicalPort. An existing pin with that clockName is reused.
			QString physicalPort;
			bool clockRowPresent = false;
			if (!facade->GetClkInInfo().isNull())
			{
				physicalPort = facade->GetClkInInfo()->GetPhysicalPort();
				clockRowPresent = true;
			}
			else if (!facade->GetCmuDivSrcInfo().isNull())
			{
				physicalPort = facade->GetCmuDivSrcInfo()->GetPhysicalPort();
				clockRowPresent = true;
			}
			else if (!facade->GetCmuDivInfo().isNull())
			{
				physicalPort = facade->GetCmuDivInfo()->GetPhysicalPort();
				clockRowPresent = true;
			}
			else if (!facade->GetCmuOutSrcInfo().isNull())
			{
				physicalPort = facade->GetCmuOutSrcInfo()->GetPhysicalPort();
				clockRowPresent = true;
			}
			else if (!facade->GetCmuOutInfo().isNull())
			{
				physicalPort = facade->GetCmuOutInfo()->GetPhysicalPort();
				clockRowPresent = true;
			}

			if (hasClockName && !clockRowPresent && rstSync.isNull() && idealNet.isNull())
			{
				return false;
			}

			QString pinRef;
			QString rootPhysicalPort;
			if (hasClockName && clockRowPresent)
			{
				QString logicalPort;
				if (!facade->GetClkInInfo().isNull())
				{
					logicalPort = facade->GetClkInInfo()->GetLogicalPort();
				}
				else if (!facade->GetCmuDivSrcInfo().isNull())
				{
					logicalPort = facade->GetCmuDivSrcInfo()->GetLogicalPort();
				}
				else if (!facade->GetCmuDivInfo().isNull())
				{
					logicalPort = facade->GetCmuDivInfo()->GetLogicalPort();
				}
				else if (!facade->GetCmuOutSrcInfo().isNull())
				{
					logicalPort = facade->GetCmuOutSrcInfo()->GetLogicalPort();
				}
				else if (!facade->GetCmuOutInfo().isNull())
				{
					logicalPort = facade->GetCmuOutInfo()->GetLogicalPort();
				}

				// Changed: 14.12.2026 — Convert the dialog's local port name to the TOP-root path before writing.
				rootPhysicalPort = Local::RootPhysicalPort(
					_ProjectDesignHandler, design, topDesign, componentInstance, logicalPort, physicalPort);
				if (rootPhysicalPort.isEmpty())
				{
					return false;
				}

				changed = Local::EnsureClockPin(ensureSdc(), clockPin, rootPhysicalPort) || changed;
				pinRef = clockPin->GetClockName().trimmed();
			}

			QSharedPointer<XmlPin::ClkInInfo> const clkIn = facade->GetClkInInfo();
			if (hasClockName
				&& clockRowPresent
				&& !clkIn.isNull()
				&& !clkIn->GetClockName().isEmpty()
				&& !clkIn->GetObjectType().isEmpty()
				&& !qFuzzyIsNull(clkIn->GetFreqMHz()))
			{
				changed = Local::UpsertItem(
					ensureSdc(),
					QStringLiteral("CLK_IN_INFO"),
					componentRef,
					clkIn->GetBusRef(),
					clkIn->GetLogicalPort(),
					rootPhysicalPort,
					pinRef,
					{
						qMakePair(QStringLiteral("freqMHz"), QString::number(clkIn->GetFreqMHz(), 'f', 1))
					}) || changed;
			}

			QSharedPointer<XmlPin::CmuDivSrcInfo> const cmuDivSrc = facade->GetCmuDivSrcInfo();
			if (hasClockName
				&& clockRowPresent
				&& !cmuDivSrc.isNull()
				&& !cmuDivSrc->GetClockName().isEmpty()
				&& !cmuDivSrc->GetObjectType().isEmpty())
			{
				changed = Local::UpsertItem(
					ensureSdc(),
					QStringLiteral("CMU_DIV_SRC_INFO"),
					componentRef,
					cmuDivSrc->GetBusRef(),
					cmuDivSrc->GetLogicalPort(),
					rootPhysicalPort,
					pinRef,
					{}) || changed;
			}

			QSharedPointer<XmlPin::CmuDivInfo> const cmuDiv = facade->GetCmuDivInfo();
			if (hasClockName
				&& clockRowPresent
				&& !cmuDiv.isNull()
				&& !cmuDiv->GetClockName().isEmpty()
				&& cmuDiv->GetDivide() != 0)
			{
				changed = Local::UpsertItem(
					ensureSdc(),
					QStringLiteral("CMU_DIV_INFO"),
					componentRef,
					cmuDiv->GetBusRef(),
					cmuDiv->GetLogicalPort(),
					rootPhysicalPort,
					pinRef,
					{
						qMakePair(QStringLiteral("sourceIdx"), QString::number(cmuDiv->GetSourceIdx())),
						qMakePair(QStringLiteral("divide"), QString::number(cmuDiv->GetDivide()))
					}) || changed;
			}

			QSharedPointer<XmlPin::CmuOutSrcInfo> const cmuOutSrc = facade->GetCmuOutSrcInfo();
			if (hasClockName
				&& clockRowPresent
				&& !cmuOutSrc.isNull()
				&& !cmuOutSrc->GetClockName().isEmpty()
				&& !cmuOutSrc->GetObjectType().isEmpty())
			{
				changed = Local::UpsertItem(
					ensureSdc(),
					QStringLiteral("CMU_OUT_SRC_INFO"),
					componentRef,
					cmuOutSrc->GetBusRef(),
					cmuOutSrc->GetLogicalPort(),
					rootPhysicalPort,
					pinRef,
					{}) || changed;
			}

			QSharedPointer<XmlPin::CmuOutInfo> const cmuOut = facade->GetCmuOutInfo();
			if (hasClockName
				&& clockRowPresent
				&& !cmuOut.isNull()
				&& !cmuOut->GetClockName().isEmpty())
			{
				// Changed: 16.12.2026 — Write ipClkKey when set so a later save keeps the IP_CLK_KEY.
				QVector<QPair<QString, QString>> cmuOutFields = {
					qMakePair(QStringLiteral("sourceIdx"), QString::number(cmuOut->GetSourceIdx()))
				};
				if (!cmuOut->GetIpClkKey().isEmpty())
				{
					cmuOutFields.append(qMakePair(QStringLiteral("ipClkKey"), cmuOut->GetIpClkKey()));
				}

				changed = Local::UpsertItem(
					ensureSdc(),
					QStringLiteral("CMU_OUT_INFO"),
					componentRef,
					cmuOut->GetBusRef(),
					cmuOut->GetLogicalPort(),
					rootPhysicalPort,
					pinRef,
					cmuOutFields) || changed;
			}

			// Changed: 14.12.2026 — The marked path is the TOP-root physicalPort.
			if (!rstSync.isNull() && !rstSync->GetPhysicalPort().isEmpty())
			{
				QString const rstHier = Local::RootPhysicalPort(
					_ProjectDesignHandler,
					design,
					topDesign,
					componentInstance,
					rstSync->GetLogicalPort(),
					rstSync->GetPhysicalPort());
				if (!rstHier.isEmpty())
				{
					rstSync->SetObjectInstanceHier(rstHier);
					changed = Local::UpsertMarkedItem(
						ensureSdc(),
						QStringLiteral("RST_SYNC_FF_OBJ"),
						componentRef,
						rstSync->GetBusRef(),
						rstSync->GetLogicalPort(),
						rstHier,
						{
							qMakePair(QStringLiteral("objectInstanceHier"), rstHier)
						}) || changed;
				}
			}

			if (!idealNet.isNull()
				&& !idealNet->GetPhysicalPort().isEmpty()
				&& !idealNet->GetObjectType().trimmed().isEmpty())
			{
				QString const idealHier = Local::RootPhysicalPort(
					_ProjectDesignHandler,
					design,
					topDesign,
					componentInstance,
					idealNet->GetLogicalPort(),
					idealNet->GetPhysicalPort());
				if (!idealHier.isEmpty())
				{
					idealNet->SetObjectInstanceHier(idealHier);
					changed = Local::UpsertMarkedItem(
						ensureSdc(),
						QStringLiteral("IDEAL_NET_OBJ"),
						componentRef,
						idealNet->GetBusRef(),
						idealNet->GetLogicalPort(),
						idealHier,
					{
						qMakePair(QStringLiteral("objectType"), idealNet->GetObjectType().trimmed()),
						qMakePair(QStringLiteral("objectInstanceHier"), idealHier)
					}) || changed;
				}
			}

			return changed;
		}

		//-----
		// Function: Sdc::ReadPortMap()
		// Changed: 14.12.2026 — Read the TOP design awm:sdc and match the TOP-root physicalPort. pinRef is clockName.
		// Changed: 12.12.2026 — Read RST_SYNC_FF_OBJ and IDEAL_NET_OBJ even when this port has no clock pin.
		// Changed: 11.12.2026 — Resolve this port's pinRef to one ClockPin and pass that pointer to each row.
		// Date: 10.12.2026
		// Builds a facade from the matching awm:item in each SDC list.
		//-----
		QSharedPointer<XmlPin::FacadeOnePhysicalPin> Sdc::ReadPortMap(
			QSharedPointer<AL_IPXACTModels::Design> const& design,
			AL_IPXACTModels::ComponentInstance* componentInstance,
			QString const& logicalPort,
			QString const& physicalPort) const
		{
			// Changed: 14.12.2026 — awm:sdc is stored on the TOP design.
			QSharedPointer<AL_IPXACTModels::Design> const topDesign = Local::FindSdcDesign(_ProjectDesignHandler, design);
			if (design.isNull() || topDesign.isNull() || topDesign->getVendorExtensions().isNull())
			{
				return Local::EmptyFacade();
			}

			QSharedPointer<AL_IPXACTModels::GenericVendorExtension> const sdc = Local::FindSdc(topDesign);
			if (sdc.isNull())
			{
				return Local::EmptyFacade();
			}

			QString const componentRef = Local::ComponentRef(componentInstance);
			QString const busRef;
			// Changed: 14.12.2026 — Match the stored TOP-root physicalPort built from the clicked local port.
			QString const rootPhysicalPort = Local::RootPhysicalPort(
				_ProjectDesignHandler, design, topDesign, componentInstance, logicalPort, physicalPort);
			if (rootPhysicalPort.isEmpty())
			{
				return Local::EmptyFacade();
			}

			QString const hier = rootPhysicalPort;
			XmlPin::ClockPins const pins = Local::LoadClockPins(sdc.data());

			AL_IPXACTModels::GenericVendorExtension* const clkInItem = Local::FindItem(
				Local::FindList(sdc.data(), QStringLiteral("CLK_IN_INFO")),
				componentRef, busRef, logicalPort, rootPhysicalPort);
			AL_IPXACTModels::GenericVendorExtension* const cmuDivSrcItem = Local::FindItem(
				Local::FindList(sdc.data(), QStringLiteral("CMU_DIV_SRC_INFO")),
				componentRef, busRef, logicalPort, rootPhysicalPort);
			AL_IPXACTModels::GenericVendorExtension* const cmuDivItem = Local::FindItem(
				Local::FindList(sdc.data(), QStringLiteral("CMU_DIV_INFO")),
				componentRef, busRef, logicalPort, rootPhysicalPort);
			AL_IPXACTModels::GenericVendorExtension* const cmuOutSrcItem = Local::FindItem(
				Local::FindList(sdc.data(), QStringLiteral("CMU_OUT_SRC_INFO")),
				componentRef, busRef, logicalPort, rootPhysicalPort);
			AL_IPXACTModels::GenericVendorExtension* const cmuOutItem = Local::FindItem(
				Local::FindList(sdc.data(), QStringLiteral("CMU_OUT_INFO")),
				componentRef, busRef, logicalPort, rootPhysicalPort);
			// Changed: 14.12.2026 — Marked pins keep busRef, so an empty busRef matches the stored bus name.
			AL_IPXACTModels::GenericVendorExtension* const rstSyncItem = Local::FindItem(
				Local::FindList(sdc.data(), QStringLiteral("RST_SYNC_FF_OBJ")),
				componentRef, busRef, logicalPort, rootPhysicalPort);
			AL_IPXACTModels::GenericVendorExtension* const idealNetItem = Local::FindItem(
				Local::FindList(sdc.data(), QStringLiteral("IDEAL_NET_OBJ")),
				componentRef, busRef, logicalPort, rootPhysicalPort);

			AL_IPXACTModels::GenericVendorExtension* const items[] = {
				clkInItem, cmuDivSrcItem, cmuDivItem, cmuOutSrcItem, cmuOutItem
			};

			// Changed: 11.12.2026 — Prefer the pinRef whose path is this port. Then any pinRef, then the path, then legacy attributes.
			QSharedPointer<XmlPin::ClockPin> clockPin;
			for (AL_IPXACTModels::GenericVendorExtension* item : items)
			{
				if (item == nullptr)
				{
					continue;
				}

				// Changed: 14.12.2026 — pinRef stores clockName.
				QSharedPointer<XmlPin::ClockPin> const found = pins.FindByClockName(
					item->attributeValue(QStringLiteral("pinRef")).trimmed());
				if (!found.isNull() && found->GetObjectInstanceHier() == hier)
				{
					clockPin = found;
					break;
				}
			}

			if (clockPin.isNull())
			{
				for (AL_IPXACTModels::GenericVendorExtension* item : items)
				{
					if (item == nullptr)
					{
						continue;
					}

					// Changed: 14.12.2026 — pinRef stores clockName.
					QSharedPointer<XmlPin::ClockPin> const found = pins.FindByClockName(
						item->attributeValue(QStringLiteral("pinRef")).trimmed());
					if (!found.isNull())
					{
						clockPin = found;
						break;
					}
				}
			}

			if (clockPin.isNull())
			{
				clockPin = pins.FindByObjectInstanceHier(hier);
			}

			if (clockPin.isNull())
			{
				for (AL_IPXACTModels::GenericVendorExtension* item : items)
				{
					if (item == nullptr)
					{
						continue;
					}

					QString const clockName = item->attributeValue(QStringLiteral("clockName")).trimmed();
					if (clockName.isEmpty())
					{
						continue;
					}

					// Changed: 14.12.2026 — ClockPin no longer takes an id.
					clockPin = AL_Sim::Factory::CreateSdcPropertyClockPin(
						clockName,
						item->attributeValue(QStringLiteral("objectType")).trimmed(),
						item->attributeValue(QStringLiteral("objectInstanceHier")).trimmed());
					break;
				}
			}

			QSharedPointer<XmlPin::ClkInInfo> clkIn;
			if (clkInItem != nullptr)
			{
				clkIn = AL_Sim::Factory::CreateSdcPropertyClkInInfo(
					clockPin,
					Local::MegaHertz(clkInItem->attributeValue(QStringLiteral("freqMHz"))),
					clkInItem->attributeValue(QStringLiteral("componentRef")),
					clkInItem->attributeValue(QStringLiteral("busRef")),
					clkInItem->attributeValue(QStringLiteral("logicalPort")),
					clkInItem->attributeValue(QStringLiteral("physicalPort")));
			}

			QSharedPointer<XmlPin::CmuDivSrcInfo> cmuDivSrc;
			if (cmuDivSrcItem != nullptr)
			{
				cmuDivSrc = AL_Sim::Factory::CreateSdcPropertyCmuDivSrcInfo(
					clockPin,
					cmuDivSrcItem->attributeValue(QStringLiteral("componentRef")),
					cmuDivSrcItem->attributeValue(QStringLiteral("busRef")),
					cmuDivSrcItem->attributeValue(QStringLiteral("logicalPort")),
					cmuDivSrcItem->attributeValue(QStringLiteral("physicalPort")));
			}

			QSharedPointer<XmlPin::CmuDivInfo> cmuDiv;
			if (cmuDivItem != nullptr)
			{
				cmuDiv = AL_Sim::Factory::CreateSdcPropertyCmuDivInfo(
					clockPin,
					Local::WholeNumber(cmuDivItem->attributeValue(QStringLiteral("sourceIdx"))),
					Local::WholeNumber(cmuDivItem->attributeValue(QStringLiteral("divide"))),
					cmuDivItem->attributeValue(QStringLiteral("componentRef")),
					cmuDivItem->attributeValue(QStringLiteral("busRef")),
					cmuDivItem->attributeValue(QStringLiteral("logicalPort")),
					cmuDivItem->attributeValue(QStringLiteral("physicalPort")));
			}

			QSharedPointer<XmlPin::CmuOutSrcInfo> cmuOutSrc;
			if (cmuOutSrcItem != nullptr)
			{
				cmuOutSrc = AL_Sim::Factory::CreateSdcPropertyCmuOutSrcInfo(
					clockPin,
					cmuOutSrcItem->attributeValue(QStringLiteral("componentRef")),
					cmuOutSrcItem->attributeValue(QStringLiteral("busRef")),
					cmuOutSrcItem->attributeValue(QStringLiteral("logicalPort")),
					cmuOutSrcItem->attributeValue(QStringLiteral("physicalPort")));
			}

			QSharedPointer<XmlPin::CmuOutInfo> cmuOut;
			if (cmuOutItem != nullptr)
			{
				cmuOut = AL_Sim::Factory::CreateSdcPropertyCmuOutInfo(
					clockPin,
					Local::WholeNumber(cmuOutItem->attributeValue(QStringLiteral("sourceIdx"))),
					cmuOutItem->attributeValue(QStringLiteral("componentRef")),
					cmuOutItem->attributeValue(QStringLiteral("busRef")),
					cmuOutItem->attributeValue(QStringLiteral("logicalPort")),
					cmuOutItem->attributeValue(QStringLiteral("physicalPort")),
					cmuOutItem->attributeValue(QStringLiteral("ipClkKey")));
			}

			QSharedPointer<XmlPin::RstSyncFfObj> rstSync;
			if (rstSyncItem != nullptr)
			{
				rstSync = AL_Sim::Factory::CreateSdcPropertyRstSyncFfObj(
					rstSyncItem->attributeValue(QStringLiteral("objectInstanceHier")),
					rstSyncItem->attributeValue(QStringLiteral("componentRef")),
					rstSyncItem->attributeValue(QStringLiteral("busRef")),
					rstSyncItem->attributeValue(QStringLiteral("logicalPort")),
					rstSyncItem->attributeValue(QStringLiteral("physicalPort")));
			}

			QSharedPointer<XmlPin::IdealNetObj> idealNet;
			if (idealNetItem != nullptr)
			{
				idealNet = AL_Sim::Factory::CreateSdcPropertyIdealNetObj(
					idealNetItem->attributeValue(QStringLiteral("objectType")),
					idealNetItem->attributeValue(QStringLiteral("objectInstanceHier")),
					idealNetItem->attributeValue(QStringLiteral("componentRef")),
					idealNetItem->attributeValue(QStringLiteral("busRef")),
					idealNetItem->attributeValue(QStringLiteral("logicalPort")),
					idealNetItem->attributeValue(QStringLiteral("physicalPort")));
			}

			return AL_Sim::Factory::CreateSdcPropertyFacade(
				clockPin, clkIn, cmuDiv, cmuDivSrc, cmuOut, cmuOutSrc, rstSync, idealNet);
		}

		//-----
		// Function: Sdc::GenerateTopSdc()
		// Changed: 16.12.2026 — IP_INST_LIST IP_CLK_KEY from CMU_OUT ipClkKey (pinRef when empty).
		// Changed: 16.12.2026 — IP_ID filters clock maps; master→slave physical bridge for QSPI/SPI wrap.
		// Changed: 15.12.2026 — IP_INST_LIST IP_CLK_KEY from IP SDC create_clock -name (physical fallback).
		// Changed: 15.12.2026 — Match ROA_TOP_261215.sdc: Find Leafcell output, SRC_NUM, [SDC report] puts.
		// Changed: 14.12.2026 — Write stored CMU_OUT sourceIdx and TOP awm:IO_INFO. Do not trace or replace those values.
		// Changed: 14.12.2026 — Read awm:sdc from the chip design only. Do not prefix stored TOP-root paths again.
		// Changed: 12.12.2026 — Write the sample header and the command block around the environment tables.
		// Changed: 12.12.2026 — Append RST_SYNC_FF_OBJ and IDEAL_NET_OBJ from pins marked on the port map.
		// Changed: 12.12.2026 — Append RST_SYNC_FF_OBJ with one CDN path per SYNC_2FF instance.
		// Changed: 12.12.2026 — Append IO_INFO for chip top_if ports after IP_INST_LIST.
		// Changed: 12.12.2026 — Append IP_INST_LIST after the CMU tables.
		// Changed: 11.12.2026 — Fill CMU_OUT sourceIdx from the traced CMU_OUT_SRC pin.
		// Changed: 11.12.2026 — Write the SDC Environment banner and all five tables.
		// Date: 10.12.2026
		// Collect hierarchical CLK_IN_INFO and write [name].sdc next to the chip XML.
		//-----
		bool Sdc::GenerateTopSdc(
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
			VLNV const& componentVlnv,
			QString const& viewName,
			QString* errorMessage) const
		{
			Local::SetError(errorMessage, QString());
			if (viewName.isEmpty())
			{
				Local::SetError(errorMessage, QStringLiteral("Select a view."));
				return false;
			}

			QSharedPointer<AL_IPXACTModels::Component const> component =
				Local::ModelOf(_ProjectDesignHandler, projectLibraryHandler, componentVlnv)
					.dynamicCast<AL_IPXACTModels::Component const>();
			if (component.isNull())
			{
				Local::SetError(
					errorMessage,
					QStringLiteral("Component was not found.\n%1").arg(componentVlnv.toString()));
				return false;
			}

			QSharedPointer<AL_IPXACTModels::Design const> design = Local::DesignOf(
				_ProjectDesignHandler,
				projectLibraryHandler,
				component->getHierRef(viewName));
			if (design.isNull())
			{
				Local::SetError(
					errorMessage,
					QStringLiteral("The selected view has no design.\n%1 / %2")
						.arg(componentVlnv.toString(), viewName));
				return false;
			}

			Local::TopSdcTables tables;
			// Changed: 14.12.2026 — Read awm:sdc from the chip design only. Stored paths are already TOP-root paths.
			Local::AppendStoredRows(design, QString(), tables);
			// Changed: 12.12.2026 — Collect IP_INST_LIST after CMU_OUT rows exist, so clock names match the generated list.
			Local::CollectIpInstances(
				_ProjectDesignHandler,
				projectLibraryHandler,
				design,
				QString(),
				component,
				QVector<Local::HierFrame>(),
				tables);
			// Changed: 14.12.2026 — Write IO_INFO from the TOP design awm:IO_INFO instead of tracing top_if ports.
			Local::CollectStoredIoInfo(design, tables);
			// Changed: 14.12.2026 — Collect marked pins from the chip design. Stored paths are already TOP-root paths.
			Local::CollectMarkedPinsOnDesign(design, tables);

			QString const xmlPath = Local::ComponentXmlPath(
				_ProjectDesignHandler,
				projectLibraryHandler,
				componentVlnv);
			if (xmlPath.isEmpty())
			{
				Local::SetError(
					errorMessage,
					QStringLiteral("Component XML path was not found.\n%1").arg(componentVlnv.toString()));
				return false;
			}

			QString const sdcPath = QFileInfo(xmlPath).absolutePath()
				+ QLatin1Char('/')
				+ componentVlnv.getName()
				+ QStringLiteral(".sdc");
			QFile file(sdcPath);
			if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
			{
				Local::SetError(
					errorMessage,
					QStringLiteral("Could not write the SDC file.\n%1").arg(sdcPath));
				return false;
			}

			QTextStream stream(&file);
			// Changed: 12.12.2026 — Write the sample header, then the tables, then the sample command block.
			stream << Local::SdcHeader();
			stream << Local::SdcEnvironment(tables);
			stream << Local::SdcCommands();
			stream.flush();
			if (stream.status() != QTextStream::Ok || file.error() != QFile::NoError)
			{
				Local::SetError(
					errorMessage,
					QStringLiteral("Could not write the SDC file.\n%1").arg(sdcPath));
				return false;
			}

			return true;
		}

		//-----
		// Function: Sdc::ListComponentSdcFiles()
		// Date: 12.12.2026
		// Collect component files whose fileType is sdc. The stored name is not resolved.
		//-----
		QVector<Sdc::ComponentSdcFile> Sdc::ListComponentSdcFiles(
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler) const
		{
			QVector<ComponentSdcFile> files;
			if (projectLibraryHandler.isNull())
			{
				return files;
			}

			for (VLNV const& vlnv : projectLibraryHandler->getAllVLNVs())
			{
				if (!vlnv.isValid() || vlnv.getType() != VLNV::COMPONENT)
				{
					continue;
				}

				QSharedPointer<AL_IPXACTModels::Component const> const component =
					projectLibraryHandler->getModelReadOnly(vlnv)
						.dynamicCast<AL_IPXACTModels::Component const>();
				if (component.isNull() || component->getFileSets().isNull())
				{
					continue;
				}

				for (QSharedPointer<AL_IPXACTModels::FileSet> const& fileSet : *component->getFileSets())
				{
					if (fileSet.isNull() || fileSet->getFiles().isNull())
					{
						continue;
					}

					for (QSharedPointer<AL_IPXACTModels::File> const& file : *fileSet->getFiles())
					{
						if (!Local::FileTypeIsSdc(file))
						{
							continue;
						}

						ComponentSdcFile item;
						item._ComponentVlnv = vlnv;
						item._FileName = file->name();
						files.append(item);
					}
				}
			}

			return files;
		}
	}
}
