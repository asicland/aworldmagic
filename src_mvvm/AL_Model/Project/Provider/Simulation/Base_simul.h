#pragma once

#include <AL_Model/Project/Provider/Base_provider.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{

				class Base : public Provider::Base
				{
					Q_OBJECT
				
				protected:
					explicit Base(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);
				
				protected:
					// Changed: 20.11.2026 — Returns the number of simulation files queued for upload.
					int Sync_SimFiles();

					/*!
					 * Save dirty sim editors whose file names match extFilter, then queue only those sim files.
					 * Added: 19.11.2026
					 *
					 * extFilter is a semicolon-separated QDir name filter, for example
					 * "Makefile;*.sh;*.py;*.f". An empty filter queues nothing.
					 * The no-argument Sync_SimFiles() still queues the full sim inventory.
					 *
					 * @param [in] extFilter Semicolon-separated file-name filters.
					 */
					void Sync_SimFiles(const QString& extFilter);

					/*!
					 * Stop a WSL simulation run unless Ubuntu is the default distribution.
					 * Added: 08.12.2026
					 *
					 * Remote, Local Windows, and Local Linux return true without running wsl.exe.
					 * On Windows and WSL, wsl.exe --status must report a default distribution
					 * whose name starts with Ubuntu. Ubuntu and Ubuntu-26.04 both pass.
					 * Any other result shows an error box and the caller must not start the run.
					 * A non-Windows build does not launch wsl.exe and returns true.
					 *
					 * @return True when the simulation run may start.
					 */
					bool RequireWslUbuntuDefault();
				};

			}; // end of 'namespace Simulation'
		};// end of 'namespace Provider'
	};// end of 'namespace Project'
};// end of 'namespace AL_Model' 

