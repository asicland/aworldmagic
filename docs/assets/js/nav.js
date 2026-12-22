/**
 * Sidebar navigation loader for AWorldMagic User Manual.
 * MANUAL_NAV is embedded from nav.json (file:// safe — no fetch required).
 * After editing nav.json, run: py -3 doc/www/user-manual/aworldmagic/_bootstrap/sync_nav_to_js.py
 */
(function () {
  'use strict';

  var MANUAL_NAV = {
  "title": {
    "ko": "AWorldMagic User Manual",
    "en": "AWorldMagic User Manual"
  },
  "home": "index.html",
  "sections": [
    {
      "id": "getting-started",
      "title": {
        "ko": "Getting Started",
        "en": "Getting Started"
      },
      "children": [
        {
          "title": {
            "ko": "Overview",
            "en": "Overview"
          },
          "href": "getting-started/overview.html"
        },
        {
          "title": {
            "ko": "Install on Windows",
            "en": "Install on Windows"
          },
          "href": "getting-started/install-app-windows.html"
        },
        {
          "id": "quick-start-windows",
          "title": {
            "ko": "Quick Start on Windows",
            "en": "Quick Start on Windows"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "getting-started/quick-start-windows.html"
            },
            {
              "title": {
                "ko": "App 설치",
                "en": "Install the App"
              },
              "href": "getting-started/install-app-windows.html"
            },
            {
              "title": {
                "ko": "WSL/Verilator 설치",
                "en": "Install WSL and Verilator"
              },
              "href": "getting-started/quick-start-windows-wsl.html"
            },
            {
              "title": {
                "ko": "RISC-V Sample Project Download",
                "en": "RISC-V Sample Project Download"
              },
              "href": "getting-started/quick-start-windows-sample.html"
            },
            {
              "title": {
                "ko": "Simulation with Verilator",
                "en": "Simulation with Verilator"
              },
              "href": "getting-started/quick-start-windows-simulation.html"
            }
          ]
        },
        {
          "id": "how-to-build-ubuntu-26",
          "title": {
            "ko": "Build on Ubuntu-26.04",
            "en": "Build on Ubuntu-26.04"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "how-to-build-ubuntu-26/overview.html"
            },
            {
              "title": {
                "ko": "Setup Ubuntu26.04-LTS",
                "en": "Setup Ubuntu26.04-LTS"
              },
              "href": "how-to-build-ubuntu-26/setup-ubuntu.html"
            },
            {
              "title": {
                "ko": "Build QT6.9.3",
                "en": "Build QT6.9.3"
              },
              "href": "how-to-build-ubuntu-26/build-qt-6.9.3.html"
            },
            {
              "title": {
                "ko": "Build Verilator v5.052",
                "en": "Build Verilator v5.052"
              },
              "href": "how-to-build-ubuntu-26/build-verilator-v5.052.html"
            },
            {
              "title": {
                "ko": "Build AWorldMagic",
                "en": "Build AWorldMagic"
              },
              "href": "how-to-build-ubuntu-26/build-aworldmagic.html"
            }
          ]
        },
        {
          "title": {
            "ko": "Custom Project 생성",
            "en": "Quick Start"
          },
          "href": "getting-started/quick-start.html"
        }
      ]
    },
    {
      "id": "gui",
      "title": {
        "ko": "GUI",
        "en": "GUI"
      },
      "children": [
        {
          "id": "main-menu",
          "title": {
            "ko": "Main Menu",
            "en": "Main Menu"
          },
          "children": [
            {
              "title": {
                "ko": "File",
                "en": "File"
              },
              "children": [
                {
                  "title": {
                    "ko": "Save Current",
                    "en": "Save Current"
                  },
                  "href": "main-menu/file/save-current.html"
                },
                {
                  "title": {
                    "ko": "Save All",
                    "en": "Save All"
                  },
                  "href": "main-menu/file/save-all.html"
                },
                {
                  "title": {
                    "ko": "Manual Reload",
                    "en": "Manual Reload"
                  },
                  "href": "main-menu/file/manual-reload.html"
                },
                {
                  "title": {
                    "ko": "Quit",
                    "en": "Quit"
                  },
                  "href": "main-menu/file/quit.html"
                }
              ]
            },
            {
              "title": {
                "ko": "Global Library",
                "en": "Global Library"
              },
              "children": [
                {
                  "title": {
                    "ko": "New",
                    "en": "New"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "IP",
                        "en": "IP"
                      },
                      "href": "main-menu/global-library/new-ip.html"
                    },
                    {
                      "title": {
                        "ko": "IO",
                        "en": "IO"
                      },
                      "href": "main-menu/global-library/new-io.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "Configure",
                    "en": "Configure"
                  },
                  "href": "main-menu/global-library/configure.html"
                }
              ]
            },
            {
              "title": {
                "ko": "Project",
                "en": "Project"
              },
              "children": [
                {
                  "title": {
                    "ko": "New",
                    "en": "New"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Project",
                        "en": "Project"
                      },
                      "href": "main-menu/project/new-project.html"
                    },
                    {
                      "title": {
                        "ko": "Design",
                        "en": "Design"
                      },
                      "href": "main-menu/project/new-design.html"
                    },
                    {
                      "title": {
                        "ko": "Design Wrapper",
                        "en": "Design Wrapper"
                      },
                      "href": "main-menu/project/new-design-wrapper.html"
                    },
                    {
                      "title": {
                        "ko": "IP",
                        "en": "IP"
                      },
                      "href": "main-menu/project/new-ip.html"
                    },
                    {
                      "title": {
                        "ko": "IO",
                        "en": "IO"
                      },
                      "href": "main-menu/project/new-io.html"
                    },
                    {
                      "title": {
                        "ko": "BusAbsDef",
                        "en": "BusAbsDef"
                      },
                      "href": "main-menu/project/new-busabsdef.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "Open Project",
                    "en": "Open Project"
                  },
                  "href": "main-menu/project/open.html"
                },
                {
                  "title": {
                    "ko": "Close Project",
                    "en": "Close Project"
                  },
                  "href": "main-menu/project/close.html"
                },
                {
                  "title": {
                    "ko": "Import Project",
                    "en": "Import Project"
                  },
                  "href": "main-menu/project/import.html"
                },
                {
                  "title": {
                    "ko": "Export Project",
                    "en": "Export Project"
                  },
                  "href": "main-menu/project/export.html"
                },
                {
                  "title": {
                    "ko": "Configure",
                    "en": "Configure"
                  },
                  "href": "main-menu/project/configure.html"
                },
                {
                  "title": {
                    "ko": "Remove Project",
                    "en": "Remove Project"
                  },
                  "href": "main-menu/project/remove.html"
                }
              ]
            },
            {
              "id": "simulation",
              "title": {
                "ko": "Simulation",
                "en": "Simulation"
              },
              "children": [
                {
                  "title": {
                    "ko": "Make TestBench",
                    "en": "Make TestBench"
                  },
                  "href": "simulation/make-testbench.html"
                },
                {
                  "title": {
                    "ko": "Make Tb Option",
                    "en": "Make Tb Option"
                  },
                  "href": "simulation/make-tb-option.html"
                },
                {
                  "title": {
                    "ko": "Select/Build TestCase",
                    "en": "Select/Build TestCase"
                  },
                  "href": "simulation/build-select.html"
                },
                {
                  "title": {
                    "ko": "Regression Select TestCase",
                    "en": "Regression Select TestCase"
                  },
                  "href": "simulation/regression-select.html"
                },
                {
                  "title": {
                    "ko": "Verilog List",
                    "en": "Verilog List"
                  },
                  "href": "simulation/generate-verilog-list.html"
                },
                {
                  "title": {
                    "ko": "Break All",
                    "en": "Break All"
                  },
                  "href": "simulation/break-all.html"
                }
              ]
            },
            {
              "title": {
                "ko": "View",
                "en": "View"
              },
              "children": [
                {
                  "title": {
                    "ko": "Designer Shell",
                    "en": "Designer Shell"
                  },
                  "href": "main-menu/view/designer-shell.html"
                },
                {
                  "title": {
                    "ko": "Log Window",
                    "en": "Log Window"
                  },
                  "href": "main-menu/view/log-window.html"
                },
                {
                  "title": {
                    "ko": "Show Welcome Screen",
                    "en": "Show Welcome Screen"
                  },
                  "href": "main-menu/view/welcome.html"
                },
                {
                  "title": {
                    "ko": "Close All Tabs",
                    "en": "Close All Tabs"
                  },
                  "href": "main-menu/view/close-all-tabs.html"
                },
                {
                  "title": {
                    "ko": "Show Console",
                    "en": "Show Console"
                  },
                  "href": "main-menu/view/show-console.html"
                },
                {
                  "title": {
                    "ko": "Appearance",
                    "en": "Appearance"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Theme",
                        "en": "Theme"
                      },
                      "href": "main-menu/view/theme.html"
                    },
                    {
                      "title": {
                        "ko": "Accent",
                        "en": "Accent"
                      },
                      "href": "main-menu/view/accent.html"
                    },
                    {
                      "title": {
                        "ko": "Font",
                        "en": "Font"
                      },
                      "href": "main-menu/view/font.html"
                    }
                  ]
                }
              ]
            },
            {
              "title": {
                "ko": "Help",
                "en": "Help"
              },
              "children": [
                {
                  "title": {
                    "ko": "User Manual",
                    "en": "User Manual"
                  },
                  "href": "main-menu/help/user-manual.html"
                },
                {
                  "title": {
                    "ko": "About",
                    "en": "About"
                  },
                  "href": "main-menu/help/about.html"
                }
              ]
            }
          ]
        },
        {
          "id": "left-trees",
          "title": {
            "ko": "Left Trees",
            "en": "Left Trees"
          },
          "children": [
            {
              "title": {
                "ko": "Project Design Tree",
                "en": "Project Design Tree"
              },
              "children": [
                {
                  "title": {
                    "ko": "개요",
                    "en": "개요"
                  },
                  "href": "trees/project-design/overview.html"
                },
                {
                  "title": {
                    "ko": "열기",
                    "en": "열기"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Open Component",
                        "en": "Open Component"
                      },
                      "href": "trees/project-design/open-component.html"
                    },
                    {
                      "title": {
                        "ko": "Open HW Design",
                        "en": "Open HW Design"
                      },
                      "href": "trees/project-design/open-hw-design.html"
                    },
                    {
                      "title": {
                        "ko": "Open Schematic Editor (TEST)",
                        "en": "Open Schematic Editor (TEST)"
                      },
                      "href": "trees/project-design/open-schematic.html"
                    },
                    {
                      "title": {
                        "ko": "Open XML",
                        "en": "Open XML"
                      },
                      "href": "trees/project-design/open-xml.html"
                    },
                    {
                      "title": {
                        "ko": "Open Containing Folder",
                        "en": "Open Containing Folder"
                      },
                      "href": "trees/project-design/open-folder.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "편집",
                    "en": "편집"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "New Design",
                        "en": "New Design"
                      },
                      "href": "trees/project-design/new-design.html"
                    },
                    {
                      "title": {
                        "ko": "Copy to Design",
                        "en": "Copy to Design"
                      },
                      "href": "trees/project-design/copy-to-design.html"
                    },
                    {
                      "title": {
                        "ko": "Delete this Design",
                        "en": "Delete this Design"
                      },
                      "href": "trees/project-design/delete-design.html"
                    },
                    {
                      "title": {
                        "ko": "Generate Verilog",
                        "en": "Generate Verilog"
                      },
                      "href": "trees/project-design/generate-verilog.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "Excel",
                    "en": "Excel"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Export All Data to Excel",
                        "en": "Export All Data to Excel"
                      },
                      "href": "trees/project-design/export-excel.html"
                    },
                    {
                      "title": {
                        "ko": "Import All Data from Excel",
                        "en": "Import All Data from Excel"
                      },
                      "href": "trees/project-design/import-excel.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "Copy to Clipboard",
                    "en": "Copy to Clipboard"
                  },
                  "href": "trees/project-design/copy-to-clipboard.html"
                }
              ]
            },
            {
              "title": {
                "ko": "Project Library Tree",
                "en": "Project Library Tree"
              },
              "children": [
                {
                  "title": {
                    "ko": "개요",
                    "en": "개요"
                  },
                  "href": "trees/project-library/overview.html"
                },
                {
                  "title": {
                    "ko": "열기",
                    "en": "열기"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Open XML",
                        "en": "Open XML"
                      },
                      "href": "trees/project-library/open-xml.html"
                    },
                    {
                      "title": {
                        "ko": "Open Containing Folder",
                        "en": "Open Containing Folder"
                      },
                      "href": "trees/project-library/open-folder.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "Component",
                    "en": "Component"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Open Component",
                        "en": "Open Component"
                      },
                      "href": "trees/project-library/open-component.html"
                    },
                    {
                      "title": {
                        "ko": "Component Wizard",
                        "en": "Component Wizard"
                      },
                      "href": "trees/project-library/component-wizard.html"
                    },
                    {
                      "title": {
                        "ko": "Copy this VLNV",
                        "en": "Copy this VLNV"
                      },
                      "href": "trees/project-library/copy-vlnv.html"
                    },
                    {
                      "title": {
                        "ko": "Rename this VLNV",
                        "en": "Rename this VLNV"
                      },
                      "href": "trees/project-library/rename-vlnv.html"
                    },
                    {
                      "title": {
                        "ko": "Delete this VLNV",
                        "en": "Delete this VLNV"
                      },
                      "href": "trees/project-library/delete-vlnv.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "AbsDef",
                    "en": "AbsDef"
                  },
                  "href": "trees/project-library/absdef.html"
                },
                {
                  "title": {
                    "ko": "Bus",
                    "en": "Bus"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Open Bus Interface",
                        "en": "Open Bus Interface"
                      },
                      "href": "trees/project-library/open-bus.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "Excel",
                    "en": "Excel"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Export All Data to Excel",
                        "en": "Export All Data to Excel"
                      },
                      "href": "trees/project-library/export-excel.html"
                    },
                    {
                      "title": {
                        "ko": "Import All Data from Excel",
                        "en": "Import All Data from Excel"
                      },
                      "href": "trees/project-library/import-excel.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "New Design Wrapper",
                    "en": "New Design Wrapper"
                  },
                  "href": "trees/project-library/new-design-wrapper.html"
                },
                {
                  "title": {
                    "ko": "Copy to Clipboard",
                    "en": "Copy to Clipboard"
                  },
                  "href": "trees/project-library/copy-to-clipboard.html"
                },
                {
                  "title": {
                    "ko": "New",
                    "en": "New"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "IP",
                        "en": "IP"
                      },
                      "href": "trees/project-library/new-ip.html"
                    },
                    {
                      "title": {
                        "ko": "IO",
                        "en": "IO"
                      },
                      "href": "trees/project-library/new-io.html"
                    }
                  ]
                }
              ]
            },
            {
              "title": {
                "ko": "Project File Tree",
                "en": "Project File Tree"
              },
              "children": [
                {
                  "title": {
                    "ko": "개요",
                    "en": "개요"
                  },
                  "href": "trees/project-file/overview.html"
                },
                {
                  "title": {
                    "ko": "Open",
                    "en": "Open"
                  },
                  "href": "trees/project-file/open.html"
                },
                {
                  "title": {
                    "ko": "Open Containing Folder",
                    "en": "Open Containing Folder"
                  },
                  "href": "trees/project-file/open-folder.html"
                },
                {
                  "title": {
                    "ko": "Copy to Clipboard",
                    "en": "Copy to Clipboard"
                  },
                  "href": "trees/project-file/copy-to-clipboard.html"
                }
              ]
            },
            {
              "title": {
                "ko": "Global Library Tree",
                "en": "Global Library Tree"
              },
              "children": [
                {
                  "title": {
                    "ko": "개요",
                    "en": "개요"
                  },
                  "href": "trees/global-library/overview.html"
                },
                {
                  "title": {
                    "ko": "열기",
                    "en": "열기"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Open Component",
                        "en": "Open Component"
                      },
                      "href": "trees/global-library/open-component.html"
                    },
                    {
                      "title": {
                        "ko": "Open XML",
                        "en": "Open XML"
                      },
                      "href": "trees/global-library/open-xml.html"
                    },
                    {
                      "title": {
                        "ko": "Open Containing Folder",
                        "en": "Open Containing Folder"
                      },
                      "href": "trees/global-library/open-folder.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "Component",
                    "en": "Component"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "Component Wizard",
                        "en": "Component Wizard"
                      },
                      "href": "trees/global-library/component-wizard.html"
                    },
                    {
                      "title": {
                        "ko": "Copy to Project Library",
                        "en": "Copy to Project Library"
                      },
                      "href": "trees/global-library/copy-to-project.html"
                    },
                    {
                      "title": {
                        "ko": "Copy to Global Library",
                        "en": "Copy to Global Library"
                      },
                      "href": "trees/global-library/copy-to-global.html"
                    },
                    {
                      "title": {
                        "ko": "Excel",
                        "en": "Excel"
                      },
                      "href": "trees/global-library/excel.html"
                    },
                    {
                      "title": {
                        "ko": "Import All Data from Excel",
                        "en": "Import All Data from Excel"
                      },
                      "href": "trees/global-library/import-excel.html"
                    },
                    {
                      "title": {
                        "ko": "Export to ZIP",
                        "en": "Export to ZIP"
                      },
                      "href": "trees/global-library/zip.html"
                    },
                    {
                      "title": {
                        "ko": "Delete this VLNV",
                        "en": "Delete this VLNV"
                      },
                      "href": "trees/global-library/delete-vlnv.html"
                    }
                  ]
                },
                {
                  "title": {
                    "ko": "Bus",
                    "en": "Bus"
                  },
                  "href": "trees/global-library/bus.html"
                },
                {
                  "title": {
                    "ko": "Copy to Clipboard",
                    "en": "Copy to Clipboard"
                  },
                  "href": "trees/global-library/copy-to-clipboard.html"
                },
                {
                  "title": {
                    "ko": "New",
                    "en": "New"
                  },
                  "children": [
                    {
                      "title": {
                        "ko": "IP",
                        "en": "IP"
                      },
                      "href": "trees/global-library/new-ip.html"
                    },
                    {
                      "title": {
                        "ko": "IO",
                        "en": "IO"
                      },
                      "href": "trees/global-library/new-io.html"
                    },
                    {
                      "title": {
                        "ko": "Import from ZIP",
                        "en": "Import from ZIP"
                      },
                      "href": "trees/global-library/import-zip.html"
                    }
                  ]
                }
              ]
            }
          ]
        },
        {
          "id": "hw-design",
          "title": {
            "ko": "HW Design",
            "en": "HW Design"
          },
          "children": [
            {
              "title": {
                "ko": "캔버스",
                "en": "Canvas"
              },
              "href": "hw-design/canvas.html"
            },
            {
              "title": {
                "ko": "디자인 툴바",
                "en": "Design Toolbar"
              },
              "children": [
                {
                  "title": {
                    "ko": "Verilog Generator",
                    "en": "Verilog Generator"
                  },
                  "href": "hw-design/verilog-generator.html"
                },
                {
                  "title": {
                    "ko": "Tool Select",
                    "en": "Tool Select"
                  },
                  "href": "hw-design/tool-select.html"
                },
                {
                  "title": {
                    "ko": "Interconnection Tool",
                    "en": "Interconnection Tool"
                  },
                  "href": "hw-design/interconnection.html"
                },
                {
                  "title": {
                    "ko": "Interface Tool",
                    "en": "Interface Tool"
                  },
                  "href": "hw-design/interface-tool.html"
                },
                {
                  "title": {
                    "ko": "Drafting Tool",
                    "en": "Drafting Tool"
                  },
                  "href": "hw-design/drafting.html"
                },
                {
                  "title": {
                    "ko": "Toggle Off-Page Tool",
                    "en": "Toggle Off-Page Tool"
                  },
                  "href": "hw-design/off-page.html"
                },
                {
                  "title": {
                    "ko": "Label",
                    "en": "Label"
                  },
                  "href": "hw-design/label.html"
                },
                {
                  "title": {
                    "ko": "Add Column",
                    "en": "Add Column"
                  },
                  "href": "hw-design/add-column.html"
                },
                {
                  "title": {
                    "ko": "Zoom",
                    "en": "Zoom"
                  },
                  "href": "hw-design/zoom.html"
                }
              ]
            },
            {
              "title": {
                "ko": "탭",
                "en": "Tabs"
              },
              "children": [
                {
                  "title": {
                    "ko": "Detach / Close",
                    "en": "Detach / Close"
                  },
                  "href": "hw-design/tabs.html"
                }
              ]
            }
          ]
        },
        {
          "id": "component-editor",
          "title": {
            "ko": "Component Editor",
            "en": "Component Editor"
          },
          "children": [
            {
              "title": {
                "ko": "General",
                "en": "General"
              },
              "href": "component-editor/general.html"
            },
            {
              "title": {
                "ko": "File sets",
                "en": "File sets"
              },
              "href": "component-editor/file-sets.html"
            },
            {
              "title": {
                "ko": "Parameters",
                "en": "Parameters"
              },
              "href": "component-editor/parameters.html"
            },
            {
              "title": {
                "ko": "Instantiations",
                "en": "Instantiations"
              },
              "href": "component-editor/instantiations.html"
            },
            {
              "title": {
                "ko": "Views",
                "en": "Views"
              },
              "href": "component-editor/views.html"
            },
            {
              "title": {
                "ko": "Ports",
                "en": "Ports"
              },
              "href": "component-editor/ports.html"
            },
            {
              "title": {
                "ko": "Bus interfaces",
                "en": "Bus interfaces"
              },
              "href": "component-editor/bus-interfaces.html"
            }
          ]
        },
        {
          "id": "bus-definition-editor",
          "title": {
            "ko": "BusDefinition Editor",
            "en": "BusDefinition Editor"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "bus-definition-editor/overview.html"
            },
            {
              "title": {
                "ko": "VLNV and Extend",
                "en": "VLNV and Extend"
              },
              "href": "bus-definition-editor/vlnv.html"
            },
            {
              "title": {
                "ko": "Description",
                "en": "Description"
              },
              "href": "bus-definition-editor/description.html"
            },
            {
              "title": {
                "ko": "System group names",
                "en": "System group names"
              },
              "href": "bus-definition-editor/system-groups.html"
            },
            {
              "title": {
                "ko": "Constraints",
                "en": "Constraints"
              },
              "href": "bus-definition-editor/constraints.html"
            }
          ]
        },
        {
          "id": "abstraction-definition-editor",
          "title": {
            "ko": "AbstractionDefinition Editor",
            "en": "AbstractionDefinition Editor"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "abstraction-definition-editor/overview.html"
            },
            {
              "title": {
                "ko": "VLNV, Extend, and Bus",
                "en": "VLNV, Extend, and Bus"
              },
              "href": "abstraction-definition-editor/vlnv.html"
            },
            {
              "title": {
                "ko": "Wire ports (local)",
                "en": "Wire ports (local)"
              },
              "href": "abstraction-definition-editor/wire-ports-local.html"
            },
            {
              "title": {
                "ko": "Wire ports (inherit)",
                "en": "Wire ports (inherit)"
              },
              "href": "abstraction-definition-editor/wire-ports-inherit.html"
            },
            {
              "title": {
                "ko": "Wire ports (illegal)",
                "en": "Wire ports (illegal)"
              },
              "href": "abstraction-definition-editor/wire-ports-illegal.html"
            },
            {
              "title": {
                "ko": "Transactional ports",
                "en": "Transactional ports"
              },
              "href": "abstraction-definition-editor/transactional-ports.html"
            }
          ]
        },
        {
          "id": "right-panel",
          "title": {
            "ko": "Right Panel",
            "en": "Right Panel"
          },
          "children": [
            {
              "title": {
                "ko": "Component Instance Details",
                "en": "Component Instance Details"
              },
              "href": "right-panel/component-instance.html"
            },
            {
              "title": {
                "ko": "Ad-hoc Port Editor",
                "en": "Ad-hoc Port Editor"
              },
              "href": "right-panel/adhoc-port.html"
            },
            {
              "title": {
                "ko": "Design Configuration Details",
                "en": "Design Configuration Details"
              },
              "href": "right-panel/design-configuration-details.html"
            },
            {
              "title": {
                "ko": "Interface Editor",
                "en": "Interface Editor"
              },
              "href": "right-panel/interface-editor.html"
            },
            {
              "title": {
                "ko": "Connection Editor",
                "en": "Connection Editor"
              },
              "href": "right-panel/connection-editor.html"
            }
          ]
        },
        {
          "id": "bottom-panel",
          "title": {
            "ko": "Bottom Panel",
            "en": "Bottom Panel"
          },
          "children": [
            {
              "title": {
                "ko": "Console",
                "en": "Console"
              },
              "children": [
                {
                  "title": {
                    "ko": "project",
                    "en": "project"
                  },
                  "href": "designer-shell/project.html",
                  "status": "draft"
                },
                {
                  "title": {
                    "ko": "prjlib",
                    "en": "prjlib"
                  },
                  "href": "designer-shell/prjlib.html"
                },
                {
                  "title": {
                    "ko": "glib",
                    "en": "glib"
                  },
                  "href": "bottom-panel/glib.html",
                  "status": "draft"
                },
                {
                  "title": {
                    "ko": "settings",
                    "en": "settings"
                  },
                  "href": "designer-shell/settings.html",
                  "status": "draft"
                },
                {
                  "title": {
                    "ko": "componenteditor",
                    "en": "componenteditor"
                  },
                  "href": "bottom-panel/componenteditor.html",
                  "status": "draft"
                },
                {
                  "title": {
                    "ko": "design",
                    "en": "design"
                  },
                  "href": "designer-shell/design.html"
                },
                {
                  "title": {
                    "ko": "system",
                    "en": "system"
                  },
                  "href": "designer-shell/system.html"
                },
                {
                  "title": {
                    "ko": "hdl",
                    "en": "hdl"
                  },
                  "href": "designer-shell/hdl.html"
                },
                {
                  "title": {
                    "ko": "ipxact",
                    "en": "ipxact"
                  },
                  "href": "designer-shell/ipxact.html"
                },
                {
                  "title": {
                    "ko": "texteditor",
                    "en": "texteditor"
                  },
                  "href": "designer-shell/texteditor.html"
                }
              ]
            },
            {
              "title": {
                "ko": "Log Window",
                "en": "Log Window"
              },
              "href": "bottom-panel/output.html"
            }
          ]
        }
      ]
    },
    {
      "id": "global-library-catalog",
      "title": {
        "ko": "Global_Library",
        "en": "Global_Library"
      },
      "children": [
        {
          "title": {
            "ko": "Overview",
            "en": "Overview"
          },
          "href": "global-library/overview.html"
        },
        {
          "title": {
            "ko": "IP-XACT Component (IP)",
            "en": "IP-XACT Component (IP)"
          },
          "href": "global-library/ip-xact-component.html"
        },
        {
          "title": {
            "ko": "IP-XACT Bus(IO)",
            "en": "IP-XACT Bus(IO)"
          },
          "href": "global-library/ip-xact-bus-io.html"
        }
      ]
    },
    {
      "id": "asicland-bus-model",
      "title": {
        "ko": "Asicland Bus Model",
        "en": "Asicland Bus Model"
      },
      "children": [
        {
          "title": {
            "ko": "Overview",
            "en": "Overview"
          },
          "href": "asicland-bus-model/overview.html"
        },
        {
          "id": "if-pad",
          "title": {
            "ko": "If_pad",
            "en": "If_pad"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "asicland-bus-model/if-pad/overview.html"
            },
            {
              "title": {
                "ko": "absdef_ip[n]",
                "en": "absdef_ip[n]"
              },
              "href": "asicland-bus-model/if-pad/absdef-ip.html"
            },
            {
              "title": {
                "ko": "uart",
                "en": "uart"
              },
              "href": "asicland-bus-model/if-pad/uart.html"
            },
            {
              "title": {
                "ko": "qspi",
                "en": "qspi"
              },
              "href": "asicland-bus-model/if-pad/qspi.html"
            },
            {
              "title": {
                "ko": "spi_dual",
                "en": "spi_dual"
              },
              "href": "asicland-bus-model/if-pad/spi-dual.html"
            },
            {
              "title": {
                "ko": "can",
                "en": "can"
              },
              "href": "asicland-bus-model/if-pad/can.html"
            },
            {
              "title": {
                "ko": "gpio",
                "en": "gpio"
              },
              "href": "asicland-bus-model/if-pad/gpio.html"
            }
          ]
        },
        {
          "id": "if_reset_hw",
          "title": {
            "ko": "If_reset_hw",
            "en": "If_reset_hw"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "asicland-bus-model/if_reset_hw/overview.html"
            },
            {
              "title": {
                "ko": "absdef_ip[n]",
                "en": "absdef_ip[n]"
              },
              "href": "asicland-bus-model/if_reset_hw/absdef-ip.html"
            },
            {
              "title": {
                "ko": "absdef_last",
                "en": "absdef_last"
              },
              "href": "asicland-bus-model/if_reset_hw/absdef-last.html"
            },
            {
              "title": {
                "ko": "system",
                "en": "system"
              },
              "href": "asicland-bus-model/if_reset_hw/system.html"
            },
            {
              "title": {
                "ko": "cpu",
                "en": "cpu"
              },
              "href": "asicland-bus-model/if_reset_hw/cpu.html"
            },
            {
              "title": {
                "ko": "sfr",
                "en": "sfr"
              },
              "href": "asicland-bus-model/if_reset_hw/sfr.html"
            },
            {
              "title": {
                "ko": "uart",
                "en": "uart"
              },
              "href": "asicland-bus-model/if_reset_hw/uart.html"
            },
            {
              "title": {
                "ko": "gpio",
                "en": "gpio"
              },
              "href": "asicland-bus-model/if_reset_hw/gpio.html"
            },
            {
              "title": {
                "ko": "qspi",
                "en": "qspi"
              },
              "href": "asicland-bus-model/if_reset_hw/qspi.html"
            },
            {
              "title": {
                "ko": "spi_dual",
                "en": "spi_dual"
              },
              "href": "asicland-bus-model/if_reset_hw/spi-dual.html"
            },
            {
              "title": {
                "ko": "timer",
                "en": "timer"
              },
              "href": "asicland-bus-model/if_reset_hw/timer.html"
            },
            {
              "title": {
                "ko": "dma",
                "en": "dma"
              },
              "href": "asicland-bus-model/if_reset_hw/dma.html"
            },
            {
              "title": {
                "ko": "sram",
                "en": "sram"
              },
              "href": "asicland-bus-model/if_reset_hw/sram.html"
            },
            {
              "title": {
                "ko": "wdt",
                "en": "wdt"
              },
              "href": "asicland-bus-model/if_reset_hw/wdt.html"
            },
            {
              "title": {
                "ko": "can",
                "en": "can"
              },
              "href": "asicland-bus-model/if_reset_hw/can.html"
            }
          ]
        },
        {
          "id": "if-clock",
          "title": {
            "ko": "If_clock",
            "en": "If_clock"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "asicland-bus-model/if-clock/overview.html"
            },
            {
              "title": {
                "ko": "absdef_ip[n]",
                "en": "absdef_ip[n]"
              },
              "href": "asicland-bus-model/if-clock/absdef-ip.html"
            },
            {
              "title": {
                "ko": "absdef_last",
                "en": "absdef_last"
              },
              "href": "asicland-bus-model/if-clock/absdef-last.html"
            },
            {
              "title": {
                "ko": "system",
                "en": "system"
              },
              "href": "asicland-bus-model/if-clock/system.html"
            },
            {
              "title": {
                "ko": "cpu",
                "en": "cpu"
              },
              "href": "asicland-bus-model/if-clock/cpu.html"
            },
            {
              "title": {
                "ko": "sfr",
                "en": "sfr"
              },
              "href": "asicland-bus-model/if-clock/sfr.html"
            },
            {
              "title": {
                "ko": "uart",
                "en": "uart"
              },
              "href": "asicland-bus-model/if-clock/uart.html"
            },
            {
              "title": {
                "ko": "gpio",
                "en": "gpio"
              },
              "href": "asicland-bus-model/if-clock/gpio.html"
            },
            {
              "title": {
                "ko": "qspi",
                "en": "qspi"
              },
              "href": "asicland-bus-model/if-clock/qspi.html"
            },
            {
              "title": {
                "ko": "spi_dual",
                "en": "spi_dual"
              },
              "href": "asicland-bus-model/if-clock/spi-dual.html"
            },
            {
              "title": {
                "ko": "timer",
                "en": "timer"
              },
              "href": "asicland-bus-model/if-clock/timer.html"
            },
            {
              "title": {
                "ko": "dma",
                "en": "dma"
              },
              "href": "asicland-bus-model/if-clock/dma.html"
            },
            {
              "title": {
                "ko": "sram",
                "en": "sram"
              },
              "href": "asicland-bus-model/if-clock/sram.html"
            },
            {
              "title": {
                "ko": "wdt",
                "en": "wdt"
              },
              "href": "asicland-bus-model/if-clock/wdt.html"
            },
            {
              "title": {
                "ko": "can",
                "en": "can"
              },
              "href": "asicland-bus-model/if-clock/can.html"
            },
            {
              "title": {
                "ko": "Example1",
                "en": "Example1"
              },
              "href": "asicland-bus-model/if-clock/example1.html"
            }
          ]
        },
        {
          "id": "if_irq",
          "title": {
            "ko": "If_irq",
            "en": "If_irq"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "asicland-bus-model/if_irq/overview.html"
            },
            {
              "title": {
                "ko": "absdef_ip[n]",
                "en": "absdef_ip[n]"
              },
              "href": "asicland-bus-model/if_irq/absdef-ip.html"
            },
            {
              "title": {
                "ko": "absdef_last",
                "en": "absdef_last"
              },
              "href": "asicland-bus-model/if_irq/absdef-last.html"
            },
            {
              "title": {
                "ko": "gpio",
                "en": "gpio"
              },
              "href": "asicland-bus-model/if_irq/gpio.html"
            },
            {
              "title": {
                "ko": "uart",
                "en": "uart"
              },
              "href": "asicland-bus-model/if_irq/uart.html"
            },
            {
              "title": {
                "ko": "timer",
                "en": "timer"
              },
              "href": "asicland-bus-model/if_irq/timer.html"
            },
            {
              "title": {
                "ko": "dma",
                "en": "dma"
              },
              "href": "asicland-bus-model/if_irq/dma.html"
            },
            {
              "title": {
                "ko": "qspi",
                "en": "qspi"
              },
              "href": "asicland-bus-model/if_irq/qspi.html"
            },
            {
              "title": {
                "ko": "spi_dual",
                "en": "spi_dual"
              },
              "href": "asicland-bus-model/if_irq/spi-dual.html"
            },
            {
              "title": {
                "ko": "Example1",
                "en": "Example1"
              },
              "href": "asicland-bus-model/if_irq/example1.html"
            }
          ]
        },
        {
          "id": "if-ahb",
          "title": {
            "ko": "If_ahb",
            "en": "If_ahb"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "asicland-bus-model/if-ahb/overview.html"
            },
            {
              "title": {
                "ko": "absdef_ip[n]",
                "en": "absdef_ip[n]"
              },
              "href": "asicland-bus-model/if-ahb/absdef-ip.html"
            },
            {
              "title": {
                "ko": "absdef_last",
                "en": "absdef_last"
              },
              "href": "asicland-bus-model/if-ahb/absdef-last.html"
            },
            {
              "title": {
                "ko": "ahb3lite",
                "en": "ahb3lite"
              },
              "href": "asicland-bus-model/if-ahb/ahb3lite.html"
            },
            {
              "title": {
                "ko": "ahb5",
                "en": "ahb5"
              },
              "href": "asicland-bus-model/if-ahb/ahb5.html"
            },
            {
              "title": {
                "ko": "Example1",
                "en": "Example1"
              },
              "href": "asicland-bus-model/if-ahb/example1.html"
            }
          ]
        },
        {
          "id": "if-apb",
          "title": {
            "ko": "If_apb",
            "en": "If_apb"
          },
          "children": [
            {
              "title": {
                "ko": "Overview",
                "en": "Overview"
              },
              "href": "asicland-bus-model/if-apb/overview.html"
            },
            {
              "title": {
                "ko": "absdef_ip[n]",
                "en": "absdef_ip[n]"
              },
              "href": "asicland-bus-model/if-apb/absdef-ip.html"
            },
            {
              "title": {
                "ko": "absdef_last",
                "en": "absdef_last"
              },
              "href": "asicland-bus-model/if-apb/absdef-last.html"
            },
            {
              "title": {
                "ko": "apb3",
                "en": "apb3"
              },
              "href": "asicland-bus-model/if-apb/apb3.html"
            },
            {
              "title": {
                "ko": "apb4",
                "en": "apb4"
              },
              "href": "asicland-bus-model/if-apb/apb4.html"
            },
            {
              "title": {
                "ko": "apb5",
                "en": "apb5"
              },
              "href": "asicland-bus-model/if-apb/apb5.html"
            },
            {
              "title": {
                "ko": "Example1",
                "en": "Example1"
              },
              "href": "asicland-bus-model/if-apb/example1.html"
            }
          ]
        }
      ]
    }
  ]
};

  function pickTitle(node, lang) {
    if (!node) return '';
    var t = node.title;
    if (t && typeof t === 'object') {
      return t[lang] || t.ko || t.en || '';
    }
    return t || '';
  }

  function splitHref(href) {
    var hash = '';
    var query = '';
    var i = href.indexOf('#');
    if (i >= 0) {
      hash = href.substring(i);
      href = href.substring(0, i);
    }
    var j = href.indexOf('?');
    if (j >= 0) {
      query = href.substring(j);
      href = href.substring(0, j);
    }
    return { path: href, query: query, hash: hash };
  }

  function toLangHref(href, lang) {
    var parts = splitHref(href || '');
    var stripped = parts.path.replace(/\.en\.html$/i, '.html');
    var next = lang === 'en'
      ? stripped.replace(/\.html$/i, '.en.html')
      : stripped;
    return next + parts.query + parts.hash;
  }

  function getBasePath() {
    var script = document.currentScript;
    if (!script || !script.src) {
      var scripts = document.getElementsByTagName('script');
      for (var i = scripts.length - 1; i >= 0; i--) {
        if (scripts[i].src && scripts[i].src.indexOf('nav.js') !== -1) {
          script = scripts[i];
          break;
        }
      }
    }
    if (!script || !script.src) {
      return '';
    }

    var scriptPath = new URL(script.src).pathname.replace(/\\/g, '/');
    var manualSegments = scriptPath.replace(/\/assets\/js\/nav\.js$/i, '')
      .split('/').filter(Boolean);

    var pagePath = window.location.pathname.replace(/\\/g, '/');
    var pageDir = pagePath.substring(0, pagePath.lastIndexOf('/') + 1);
    var pageSegments = pageDir.split('/').filter(Boolean);

    var common = 0;
    while (common < manualSegments.length && common < pageSegments.length
        && manualSegments[common] === pageSegments[common]) {
      common++;
    }

    var ups = pageSegments.length - common;
    var downs = manualSegments.slice(common);
    return (ups > 0 ? '../'.repeat(ups) : '') + (downs.length ? downs.join('/') + '/' : '');
  }

  function normalizeHref(href) {
    try {
      var base = window.location.href;
      return new URL(href, base).pathname.replace(/\\/g, '/');
    } catch (e) {
      return href;
    }
  }

  function isActive(href) {
    var current = window.location.pathname.replace(/\\/g, '/').split('/').filter(Boolean);
    var target = normalizeHref(href).split('/').filter(Boolean);
    if (!current.length || !target.length) return false;
    var n = Math.min(current.length, target.length, 3);
    for (var i = 1; i <= n; i++) {
      if (current[current.length - i] !== target[target.length - i]) return false;
    }
    return true;
  }

  function renderLink(item, base, lang, depth) {
    var a = document.createElement('a');
    a.className = 'nav-link';
    if (depth) {
      a.classList.add('nav-link-depth-' + depth);
    }
    var href = toLangHref(item.href, lang);
    a.href = base + href;
    a.textContent = pickTitle(item, lang);
    if (item.status === 'tbd' || item.status === 'skeleton' || item.status === 'sample') {
      a.classList.add('sample');
    }
    if (isActive(base + href)) a.classList.add('active');
    return a;
  }

  function containsActive(node) {
    return !!(node && node.querySelector && node.querySelector('a.nav-link.active'));
  }

  function renderNavNodes(nodes, base, lang, depth) {
    var frag = document.createDocumentFragment();
    (nodes || []).forEach(function (node) {
      if (node.children) {
        var group = document.createElement('details');
        group.className = 'nav-group';
        group.setAttribute('data-depth', String(depth));
        var gt = document.createElement('summary');
        gt.className = 'nav-group-title';
        gt.textContent = pickTitle(node, lang);
        var kids = renderNavNodes(node.children, base, lang, depth + 1);
        group.open = containsActive(kids);
        group.appendChild(gt);
        group.appendChild(kids);
        frag.appendChild(group);
      } else {
        frag.appendChild(renderLink(node, base, lang, depth));
      }
    });
    return frag;
  }

  function renderSection(section, base, lang) {
    var details = document.createElement('details');
    details.className = 'nav-section';
    var title = document.createElement('summary');
    title.className = 'nav-section-title';
    title.textContent = pickTitle(section, lang);
    var kids = renderNavNodes(section.children || [], base, lang, 1);
    details.open = containsActive(kids);
    details.appendChild(title);
    details.appendChild(kids);
    return details;
  }

  function renderNav(sidebar, nav, base, lang) {
    sidebar.innerHTML = '';
    var homeHref = base + toLangHref(nav.home || 'index.html', lang);

    var logoLink = document.createElement('a');
    logoLink.className = 'sidebar-logo';
    logoLink.href = homeHref;
    var logo = document.createElement('img');
    logo.src = base + 'picture/asicland_logo.png';
    logo.alt = 'Asicland';
    logoLink.appendChild(logo);
    sidebar.appendChild(logoLink);

    var title = document.createElement('div');
    title.className = 'sidebar-title';
    var home = document.createElement('a');
    home.href = homeHref;
    home.textContent = pickTitle(nav, lang) || 'Manual';
    title.appendChild(home);
    sidebar.appendChild(title);

    (nav.sections || []).forEach(function (section) {
      sidebar.appendChild(renderSection(section, base, lang));
    });
  }

  function init() {
    var sidebar = document.getElementById('sidebar');
    if (!sidebar) return;

    var base = getBasePath();
    renderNav(sidebar, MANUAL_NAV, base, 'ko');
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', init);
  } else {
    init();
  }
})();
