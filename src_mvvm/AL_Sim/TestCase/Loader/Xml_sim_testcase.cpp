#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/TestCase/Loader/Xml.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::PlusargList()
		// Date: 14.11.2026
		// Collects Plusarg and Plusargs tokens from one Testcases element.
		//-----
		QStringList PlusargList(const QDomElement& testcasesElement)
		{
			QStringList plusargList;
			for (QDomElement child = testcasesElement.firstChildElement();
				!child.isNull();
				child = child.nextSiblingElement())
			{
				const QString tagName = child.tagName();
				if (tagName != QStringLiteral("Plusarg") && tagName != QStringLiteral("Plusargs"))
				{
					continue;
				}

				const QStringList tokens = child.text().split(
					QRegularExpression(QStringLiteral("\\s+")),
					Qt::SkipEmptyParts);
				plusargList.append(tokens);
			}

			return plusargList;
		}

		//-----
		// Function: Local::AbsolutePath()
		// Date: 16.11.2026
		// Joins the resolved testcase directory and the testcase name.
		// An empty directory stays empty so the name is not resolved against the
		// current working directory.
		//-----
		QString AbsolutePath(const QString& testCaseDirectory, const QString& name)
		{
			if (testCaseDirectory.isEmpty())
			{
				return QString();
			}

			return QDir(testCaseDirectory).absoluteFilePath(name);
		}
	}
}

namespace AL_Sim
{
	namespace TestCase
	{
		namespace Loader
		{
			//-----
			// Function: Xml::Xml()
			// Changed: 16.11.2026 — Store testCaseDirectory/name on each Item.
			// Changed: 14.11.2026 — Collect Plusarg and Plusargs tokens, then store one ItemList.
			// Date: 14.11.2026
			// Reads every Testcases element. Failure leaves the list empty.
			//-----
			Xml::Xml(const QString& testCaseXmlPath, const QString& testCaseDirectory)
			{
				if (testCaseXmlPath.isEmpty())
				{
					return;
				}

				QFile file(testCaseXmlPath);
				if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
				{
					return;
				}

				QDomDocument document;
				const QDomDocument::ParseResult parseResult = document.setContent(&file);
				file.close();
				if (!parseResult)
				{
					return;
				}

				// Finished rows passed to the read-only ItemList. Added: 14.11.2026
				QList<Item> rows;
				const QDomNodeList testcases = document.elementsByTagName(QStringLiteral("Testcases"));
				for (int index = 0; index < testcases.count(); ++index)
				{
					const QDomElement testcasesElement = testcases.at(index).toElement();
					// Testcase name for this row. Added: 14.11.2026
					const QString name = testcasesElement.firstChildElement(QStringLiteral("Testcase")).text().trimmed();
					if (name.isEmpty())
					{
						continue;
					}

					// Plusarg tokens from this Testcases element only. Added: 14.11.2026
					const QStringList plusargList = Local::PlusargList(testcasesElement);
					// Absolute directory for this testcase name. Added: 16.11.2026
					const QString absolutePath = Local::AbsolutePath(testCaseDirectory, name);
					rows.append(Item(name, plusargList, absolutePath));
				}

				_ItemList = ItemList(rows);
			}

			//-----
			// Function: Xml::GetItemList()
			// Date: 14.11.2026
			// Returns the ItemList stored by the constructor.
			//-----
			const ItemList& Xml::GetItemList() const
			{
				return _ItemList;
			}

		}
	}
}
