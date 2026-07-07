#include "sierrachart.h"
#include <fstream>

SCDLLName("Study Dumper") SCSFExport scsf_DumpChartStudiesToFile(SCStudyInterfaceRef sc)
{
    SCInputRef DumpSwitch = sc.Input[0];
    SCInputRef AlertsOnly = sc.Input[1];
    SCInputRef UnstarHidden = sc.Input[2];
    SCInputRef AIOutput = sc.Input[3];

    if (sc.SetDefaults)
    {
        sc.GraphName = "Dump Chart Studies To File v2";
        sc.GraphRegion = 0;
        sc.HideStudy = 1;

        sc.AutoLoop = 0;

        DumpSwitch.Name = "Dump Study Information";
        DumpSwitch.SetYesNo(false);

        AlertsOnly.Name = "Studies With Alert Conditions";
        AlertsOnly.SetYesNo(false);

        UnstarHidden.Name = "Unstar Hidden Studies";
        UnstarHidden.SetYesNo(false);

        AIOutput.Name = "Generate AI-Compatible Output";
        AIOutput.SetYesNo(false);

        return;
    }

    // ---------------------------------------------------------
    // Only run when switch enabled
    // ---------------------------------------------------------

    if (!DumpSwitch.GetYesNo())
        return;

    // ---------------------------------------------------------
    // Build filename
    // ---------------------------------------------------------

    SCString ChartbookName = sc.ChartbookName();

    SCString ChartName = sc.GetChartName(sc.ChartNumber);

    SCString FileName;

    FileName.Format("%s_%s_Studies.txt", ChartbookName.GetChars(), ChartName.GetChars());

    SCString FullPath = sc.DataFilesFolder();

    FullPath += "\\";

    FullPath += FileName;
    
    char NewStudyName[255];

    // ---------------------------------------------------------
    // Open file
    // ---------------------------------------------------------

    std::ofstream OutFile(FullPath.GetChars());

    if (!OutFile.is_open())
    {
        sc.AddMessageToLog("Failed to open output file.", 1);

        DumpSwitch.SetYesNo(false);

        return;
    }

    if (!AIOutput.GetYesNo()) // Standard output
    {
        // ---------------------------------------------------------
        // Header
        // ---------------------------------------------------------

        OutFile << "====================================\n";
        OutFile << "SIERRA CHART STUDY DUMP\n";
        OutFile << "====================================\n\n";

        OutFile << "Chartbook: " << ChartbookName.GetChars() << "\n";

        OutFile << "Chart: " << ChartName.GetChars() << "\n";

        OutFile << "Chart Number: " << sc.ChartNumber << "\n\n";

        // ---------------------------------------------------------
        // Enumerate studies
        // ---------------------------------------------------------

        int StudyIndex = 0;

        for (int StudyIndex = 0; StudyIndex < 200; ++StudyIndex)
        {
            int StudyID = sc.GetStudyIDByIndex(sc.ChartNumber, StudyIndex);

            if (StudyID <= 0)
                continue;

            // -----------------------------------------------------
            // Study name
            // -----------------------------------------------------

            SCString StudyName = sc.GetStudyNameFromChart(sc.ChartNumber, StudyID);

            if (UnstarHidden.GetYesNo())
            {
                if ((StudyName[0] == '*' || StudyName[0] == '-') && StudyName[1] != '*')
                {
                    strcpy(NewStudyName,StudyName);
                    
                    if (sc.GetStudyVisibilityState(StudyID) == 0)
                    {
                        NewStudyName[0] = '-';
                        sc.SetChartStudyShortName(sc.ChartNumber, StudyID, NewStudyName);
                    }
                    else
                    {
                        NewStudyName[0] = '*';
                        sc.SetChartStudyShortName(sc.ChartNumber, StudyID, NewStudyName);
                    }
                }
            }

            OutFile << "------------------------------------\n";

            OutFile << "Study Index: " << StudyIndex << "\n";

            OutFile << "Study Name: " << StudyName.GetChars();

            if (sc.GetStudyVisibilityState(StudyID) == 0)
                OutFile << " (HIDDEN)";

            OutFile << "\n";

            OutFile << "Study ID: " << StudyID << "\n\n";
            
            // -----------------------------------------------------
            // Internal identifier
            // -----------------------------------------------------

            /*
             * SCString Identifier;
             *
             * sc.GetStudyInternalIdentifier( sc.ChartNumber,
             * StudyID, Identifier );
             *
             * OutFile << "Alert / Identifier:\n";
             *
             * if (Identifier.GetLength() > 0) OutFile <<
             * Identifier.GetChars() << "\n\n"; else OutFile <<
             * "(None)\n\n";
             */

            // -----------------------------------------------------
            // Subgraphs
            // -----------------------------------------------------

            OutFile << "Subgraphs:\n";

            for (int SG = 0; SG < SC_SUBGRAPHS_AVAILABLE; ++SG)
            {
                SCString SGName = sc.GetStudySubgraphName(
                    // sc.ChartNumber,
                    StudyID, SG);

                if (SGName.IsEmpty())
                    continue;

                int DrawStyle = 0;

                sc.GetStudySubgraphDrawStyle(sc.ChartNumber, StudyID, SG, DrawStyle);

                if (DrawStyle != DRAWSTYLE_HIDDEN && DrawStyle != DRAWSTYLE_IGNORE)
                {
                    OutFile << "  ID" << StudyID;

                    OutFile << ".SG" << SG + 1 << "\t";

                    OutFile << "    Name: " << SGName.GetChars() << "\t";

                    OutFile << "  Drawstyle: " << (int)DrawStyle << "\n";
                }
            }

            OutFile << "\n";
        }
    }
    else // AI output
    {
        OutFile << "Given the following study descriptions and parameters:"
                << "\n\n";

        int StudyIndex = 0;

        for (int StudyIndex = 0; StudyIndex < 200; ++StudyIndex)
        {
            int StudyID = sc.GetStudyIDByIndex(sc.ChartNumber, StudyIndex);

            if (StudyID <= 0)
                continue;

            // -----------------------------------------------------
            // Study name
            // -----------------------------------------------------

            SCString StudyName = sc.GetStudyNameFromChart(sc.ChartNumber, StudyID);

            if (UnstarHidden.GetYesNo())
            {
                if ((StudyName[0] == '*' || StudyName[0] == '-') && StudyName[1] != '*')
                {
                    strcpy(NewStudyName,StudyName);
                    
                    if (sc.GetStudyVisibilityState(StudyID) == 0)
                    {
                        NewStudyName[0] = '-';
                        sc.SetChartStudyShortName(sc.ChartNumber, StudyID, NewStudyName);
                    }
                    else
                    {
                        NewStudyName[0] = '*';
                        sc.SetChartStudyShortName(sc.ChartNumber, StudyID, NewStudyName);
                    }
                }
            }

            if (StudyName[0] == '*' && StudyName[1] != '*')
            {
                OutFile << "Study ID: " << StudyID << "\t";
                OutFile << "Study Name: " << StudyName.GetChars() << "\n";

                for (int SG = 0; SG < SC_SUBGRAPHS_AVAILABLE; ++SG)
                {
                    SCString SGName = sc.GetStudySubgraphName(
                        // sc.ChartNumber,
                        StudyID, SG);

                    if (SGName.IsEmpty())
                        continue;
                    OutFile << "  ID" << StudyID;
                    OutFile << ".SG" << SG + 1 << "\t";

                    OutFile << "    Name: " << SGName.GetChars() << "\n";
                }
                OutFile << "\n";
            }
        }
        OutFile << "\n";

        OutFile << "Translate the following alert condition code into English:";

        OutFile << "\n\n";
    }

    OutFile.close();

    // ---------------------------------------------------------
    // Reset switch to NO
    // ---------------------------------------------------------

    DumpSwitch.SetYesNo(false);

    // ---------------------------------------------------------
    // Notify user
    // ---------------------------------------------------------

    SCString Msg;

    Msg.Format("Study dump complete: %s", FullPath.GetChars());

    sc.AddMessageToLog(Msg, 0);
}
