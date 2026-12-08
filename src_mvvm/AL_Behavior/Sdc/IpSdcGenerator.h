#pragma once

#include <AL_Behavior/BuildOptionsH.h>

namespace AL_Behavior
{
    namespace Sdc
    {
        /*!
         * Outcome of a single IP SDC generation run.
         * Added: 13.09.2026
         *
         * The generator is used from the UI, so instead of printing to stdout like the
         * original Python script it collects every human readable message in InfoLines
         * and reports hard failures through Success / ErrorMessage.
         */
        struct GenerateResult
        {
            //! True when the output SDC file was written. Added: 13.09.2026
            bool Success = false;

            //! Reason of failure, empty when Success is true. Added: 13.09.2026
            QString ErrorMessage;

            //! Short IP name resolved from the output file name, e.g. "DMA". Added: 13.09.2026
            QString IpName;

            //! Human readable log lines for the UI (clock mapping, paths, warnings). Added: 13.09.2026
            QStringList InfoLines;
        };

        /*!
         * Generates a top level SDC file for a single ASICLAND IP from the IP local SDC.
         * Added: 13.09.2026
         *
         * C++ port of the Python class IP_SDCGenerator
         * (soc_tool/bin/sdc_generation/generate_sdc.py). The transformation pipeline and
         * the regular expressions follow the Python implementation step by step so that
         * both tools produce the same SDC content.
         *
         * The class keeps mutable per-run state, therefore instances are private and the
         * only entry point is the static Generate().
         */
        class AL_BEHAVIOR_EXPORT IpSdcGenerator
        {
        public:
            /*!
             * Reads the IP local SDC, rewrites every constraint for the SoC hierarchy and
             * writes the result to the output path.
             * Added: 13.09.2026
             *
             * The IP identity (hierarchy / clock / id variable names) is resolved from the
             * output file name, exactly like the Python variable_names_required(): the
             * lower cased output path must contain one of the supported module keys
             * (alclgpio0100, alcluart0100, alcldma0100, alclspi0100, alclqspi0100).
             *
             * @param [in] originAbsPath Absolute path of the IP local SDC used as input.
             * @param [in] outAbsPath    Absolute path of the SDC file to write.
             *
             * @return Result holding the success flag, the resolved IP name and log lines.
             */
            static GenerateResult Generate(const QString& originAbsPath, const QString& outAbsPath);

        private:
            //! Variable names of one supported IP, mirrors the Python ip_variables dict. Added: 13.09.2026
            struct IpVariables
            {
                QString Hier;
                QString Pclk;
                QString Uclk;
                QString Id;
                QString Name;
            };

            //! One "generated variable" / "original SDC name" pair for the UI log. Added: 13.09.2026
            struct ClockLogEntry
            {
                QString Variable;
                QString Original;
            };

            /*!
             * Creates a generator bound to one input / output file pair.
             * Added: 13.09.2026
             *
             * @param [in] originAbsPath Absolute path of the IP local SDC.
             * @param [in] outAbsPath    Absolute path of the SDC file to write.
             */
            IpSdcGenerator(const QString& originAbsPath, const QString& outAbsPath);

            /*!
             * Runs the whole pipeline and writes the output file.
             * Added: 13.09.2026
             *
             * @return Result of the run, see GenerateResult.
             */
            GenerateResult Run();

            /*!
             * Resolves _IpVariables from the output file name.
             * Added: 13.09.2026
             *
             * @return True when the output file name matches a supported module key.
             */
            bool VariableNamesRequired();

            /*!
             * Builds the banner comment block prepended to the generated SDC.
             * Added: 13.09.2026
             *
             * @return Header lines, the last one carries a trailing newline like in Python.
             */
            QStringList Header() const;

            /*!
             * Loads the input SDC into _FlattenLines, joining backslash continued lines.
             * Added: 13.09.2026
             *
             * @param [out] errorMessage Filled when the input file cannot be opened.
             *
             * @return True when the file was read.
             */
            bool ReadFlatten(QString& errorMessage);

            //! Drops constraint commands that must not be re-applied at SoC level. Added: 13.09.2026
            void RemoveCommands();

            //! Rewrites every get_* object reference of generic commands to [get_pins ${IP_HIER}...]. Added: 13.09.2026
            void ExtractSdcAllCommand();

            //! Drops port based set_ideal_network lines and prefixes pin based ones. Added: 13.09.2026
            void SetIdealNetwork();

            //! Collects create_clock definitions into _ClockIpInfo and removes the lines. Added: 13.09.2026
            void CreateClock();

            //! Rebuilds create_generated_clock lines against the SoC hierarchy variables. Added: 13.09.2026
            void CreateGeneratedClock();

            //! Maps clock names inside set_clock_groups to the generated SoC clock variables. Added: 13.09.2026
            void SetClockGroups();

            //! Replaces a leading clock argument of remaining commands by its mapped variable. Added: 13.09.2026
            void UpdateExtractSdcAllCommand();

            //! Rewrites set_false_path clock / cell / port references. Added: 13.09.2026
            void SetFalsePath();

            //! Rewrites set_multicycle_path clock / cell / port references. Added: 13.09.2026
            void SetMulticyclePath();

            //! Prefixes the collection argument of sizeof_collection with ${IP_HIER} and -quiet. Added: 13.09.2026
            void SizeofCollection();

            //! Flattens braces and prefixes set_case_analysis objects with ${IP_HIER}. Added: 13.09.2026
            void SetCaseAnalysis();

            //! Final pass adding the IP id prefix to every still unresolved [get_clocks ...]. Added: 13.09.2026
            void GetClocksRuleFinalize();

            /*!
             * Splits one create_generated_clock command into target and flag values.
             * Added: 13.09.2026
             *
             * Keys are "target_type", "target" and one entry per "-flag" found, using the
             * flag name without the leading dash. A flag without value is stored as an
             * invalid QVariant so that callers can tell it apart from an empty value,
             * matching the Python None.
             *
             * @param [in] block The full create_generated_clock command line.
             *
             * @return Parsed key / value map.
             */
            QVariantMap ParseGeneratedClockBlock(const QString& block) const;

            /*!
             * Turns the first -from / -to placed before a [get_port(s) ...] object into -th.
             * Added: 13.09.2026
             *
             * @param [in] line Command line to patch.
             *
             * @return Patched line, or the input when no port object is present.
             */
            QString UpdateFromToThIfGetPort(const QString& line) const;

            /*!
             * Turns every -from / -to placed before a [get_pins ...] object into -th.
             * Added: 13.09.2026
             *
             * @param [in] line Command line to patch.
             *
             * @return Patched line, or the input when no pin object is present.
             */
            QString UpdateFromToThIfGetPin(const QString& line) const;

            /*!
             * Tells whether _ClockIpInfo holds the given key.
             * Added: 13.09.2026
             *
             * @param [in] key Clock name, port name or "<clock>_type" metadata key.
             *
             * @return True when the key exists.
             */
            bool HasClockInfo(const QString& key) const;

            /*!
             * Reads a string entry of _ClockIpInfo.
             * Added: 13.09.2026
             *
             * @param [in] key Clock name, port name or "<clock>_type" metadata key.
             *
             * @return The stored string, empty when the key is missing or holds a map.
             */
            QString ClockInfo(const QString& key) const;

            /*!
             * Appends one clock mapping to the UI log, replacing an existing entry in place.
             * Added: 13.09.2026
             *
             * @param [in] variable Generated Tcl variable name, e.g. "DMA_PCLK_OBJ".
             * @param [in] original Name used by the IP local SDC, e.g. "clk_apb".
             */
            void RecordClockLog(const QString& variable, const QString& original);

            /*!
             * Records a warning that the Python script would turn into an exception.
             * Added: 13.09.2026
             *
             * @param [in] message Warning text appended to _InfoLines with a [WARN] tag.
             */
            void AddWarning(const QString& message);

            //! Absolute path of the IP local SDC used as input. Added: 13.09.2026
            QString _OriginFile;

            //! Absolute path of the SDC file to write. Added: 13.09.2026
            QString _OutFile;

            //! Working set of SDC lines, rewritten in place by every pipeline step. Added: 13.09.2026
            QStringList _FlattenLines;

            /*!
             * Clock mapping collected from create_clock / create_generated_clock.
             * Added: 13.09.2026
             *
             * Mirrors the Python clock_ip_info dict and therefore mixes value kinds:
             * a decimal index key holds a QVariantMap with old_name / old_obj / new_name /
             * new_obj, a port or clock name key holds the generated variable name, and a
             * "<clock>_type" key holds either "create_clock" or "create_generated_clock".
             */
            QVariantMap _ClockIpInfo;

            //! Variable names of the IP resolved from the output file name. Added: 13.09.2026
            IpVariables _IpVariables;

            //! Ordered "generated variable" / "original name" pairs shown in the UI log. Added: 13.09.2026
            QList<ClockLogEntry> _PrettyPrintClockIpInfo;

            //! Log lines collected during the run, copied into GenerateResult. Added: 13.09.2026
            QStringList _InfoLines;
        };
    }
}
