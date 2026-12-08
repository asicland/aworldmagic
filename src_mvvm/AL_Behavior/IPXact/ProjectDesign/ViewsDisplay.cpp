#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/ViewsDisplay.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			namespace
			{
				//! Design document and optional design configuration for one hierarchical view. Added: 12.10.2026
				struct ResolvedDesignDocs
				{
					QSharedPointer<AL_IPXACTModels::Design const> Design;
					QSharedPointer<AL_IPXACTModels::DesignConfiguration const> DesignConfiguration;
				};

				//! Two spaces per indent level. Added: 12.10.2026
				QString Indent(int depth)
				{
					return QString(depth * 2, QLatin1Char(' '));
				}

				//! View with this name, or null. Added: 12.10.2026
				QSharedPointer<AL_IPXACTModels::View> FindView(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& viewName)
				{
					if (!component)
					{
						return QSharedPointer<AL_IPXACTModels::View>();
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View>>> const views =
						component->getViews();
					if (!views)
					{
						return QSharedPointer<AL_IPXACTModels::View>();
					}

					for (QSharedPointer<AL_IPXACTModels::View> const& view : *views)
					{
						if (view && view->name() == viewName)
						{
							return view;
						}
					}

					return QSharedPointer<AL_IPXACTModels::View>();
				}

				//-----
				// Function: ResolveDesignDocuments()
				// Date: 12.10.2026
				// Same order as LibraryUtils::getDesign, using getModelReadOnly only.
				// getDesignVLNV() / getDesign() are not used; they raise UI errors.
				//-----
				ResolvedDesignDocs ResolveDesignDocuments(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& handler,
					VLNV const& hierRef)
				{
					ResolvedDesignDocs docs;
					if (!handler || !hierRef.isValid())
					{
						return docs;
					}

					VLNV typedRef = hierRef;
					typedRef.setType(handler->getDocumentType(hierRef));

					if (typedRef.getType() == VLNV::DESIGNCONFIGURATION)
					{
						docs.DesignConfiguration = handler->getModelReadOnly(typedRef)
							.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
						if (!docs.DesignConfiguration)
						{
							return docs;
						}

						VLNV designRef = docs.DesignConfiguration->getDesignRef();
						if (!designRef.isValid())
						{
							return docs;
						}

						designRef.setType(handler->getDocumentType(designRef));
						if (designRef.getType() != VLNV::DESIGN)
						{
							return docs;
						}

						docs.Design = handler->getModelReadOnly(designRef)
							.dynamicCast<AL_IPXACTModels::Design const>();
					}
					else if (typedRef.getType() == VLNV::DESIGN)
					{
						docs.Design = handler->getModelReadOnly(typedRef)
							.dynamicCast<AL_IPXACTModels::Design const>();
					}

					return docs;
				}
			}

			//-----
			// Function: ViewsDisplay::ViewsDisplay()
			// Date: 12.10.2026
			// Bind ProjectDesignHandler for view listing.
			//-----
			ViewsDisplay::ViewsDisplay(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
				: _ProjectDesignHandler(projectDesignHandler)
			{
			}

			//-----
			// Function: ViewsDisplay::Run()
			// Date: 12.10.2026
			// List view names. Recursive mode appends design instances under hierarchical views.
			//-----
			ViewsDisplayResult ViewsDisplay::Run(VLNV const& componentVlnv, bool recursive) const
			{
				ViewsDisplayResult result;

				if (_ProjectDesignHandler.isNull())
				{
					result.Text = QStringLiteral("Project design handler is not available.");
					return result;
				}

				VLNV typedVlnv = componentVlnv;
				typedVlnv.setType(VLNV::COMPONENT);

				// Root must be a Project Design component. contains() also matches
				// Project Library, which is not this command's root. Added: 12.10.2026
				if (!_ProjectDesignHandler->containsInDesignCache(typedVlnv)
					|| _ProjectDesignHandler->getDocumentType(typedVlnv) != VLNV::COMPONENT)
				{
					result.Text = QStringLiteral("Component is not in Project Design: %1")
						.arg(typedVlnv.toString());
					return result;
				}

				QSharedPointer<AL_IPXACTModels::Component const> const component =
					_ProjectDesignHandler->getModelReadOnly(typedVlnv)
						.dynamicCast<AL_IPXACTModels::Component const>();
				if (!component)
				{
					result.Text = QStringLiteral("Component is not in Project Design: %1")
						.arg(typedVlnv.toString());
					return result;
				}

				QStringList lines;
				lines.append(typedVlnv.toString());

				QSet<QString> visited;
				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View>>> const views =
					component->getViews();
				if (views)
				{
					for (QSharedPointer<AL_IPXACTModels::View> const& view : *views)
					{
						if (!view)
						{
							continue;
						}

						// View line is one indent. Instances of that view start at two. Added: 12.10.2026
						lines.append(Indent(1) + view->name());
						if (recursive && view->isHierarchical())
						{
							AppendInstances(component, view->name(), 2, visited, lines);
						}
					}
				}

				result.Ok = true;
				result.Text = lines.join(QStringLiteral("\n"));
				return result;
			}

			//-----
			// Function: ViewsDisplay::AppendInstances()
			// Date: 12.10.2026
			// List component instances of one view and follow each hierarchical active view.
			//-----
			void ViewsDisplay::AppendInstances(
				QSharedPointer<AL_IPXACTModels::Component const> const& component,
				QString const& viewName,
				int depth,
				QSet<QString>& visited,
				QStringList& lines) const
			{
				if (!component)
				{
					return;
				}

				// Path key. Removed on return so a shared child is listed again;
				// a loop prints cycle and stops that branch. Added: 12.10.2026
				QString const visitKey = component->getVlnv().toString()
					+ QLatin1Char('\n')
					+ viewName;
				QString const indent = Indent(depth);
				if (visited.contains(visitKey))
				{
					lines.append(indent + QStringLiteral("cycle"));
					return;
				}
				visited.insert(visitKey);

				ResolvedDesignDocs const docs = ResolveDesignDocuments(
					_ProjectDesignHandler,
					component->getHierRef(viewName));
				if (!docs.Design)
				{
					lines.append(indent + QStringLiteral("unresolved"));
					visited.remove(visitKey);
					return;
				}

				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> const instances =
					docs.Design->getComponentInstances();
				if (instances)
				{
					for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance : *instances)
					{
						if (!instance)
						{
							continue;
						}

						QString activeView;
						if (docs.DesignConfiguration)
						{
							activeView = docs.DesignConfiguration->getActiveView(instance->getInstanceName());
						}

						QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> const compRef =
							instance->getComponentRef();
						QString vlnvText;
						QSharedPointer<AL_IPXACTModels::Component const> childComponent;
						if (compRef)
						{
							vlnvText = compRef->toString();
							if (compRef->isValid())
							{
								childComponent = _ProjectDesignHandler->getModelReadOnly(*compRef)
									.dynamicCast<AL_IPXACTModels::Component const>();
							}
						}

						QString line = indent
							+ instance->getInstanceName()
							+ QStringLiteral("  ")
							+ vlnvText
							+ QStringLiteral("  view=")
							+ activeView;
						if (instance->isDraft())
						{
							line += QStringLiteral(" (draft)");
						}
						if (!childComponent)
						{
							line += QStringLiteral(" (not found)");
						}
						lines.append(line);

						if (childComponent && !activeView.isEmpty())
						{
							QSharedPointer<AL_IPXACTModels::View> const childView =
								FindView(childComponent, activeView);
							if (childView && childView->isHierarchical())
							{
								AppendInstances(childComponent, activeView, depth + 1, visited, lines);
							}
						}
					}
				}

				visited.remove(visitKey);
			}
		}
	}
}
