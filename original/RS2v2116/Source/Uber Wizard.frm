VERSION 5.00
Begin VB.Form frmUberWizard 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Tome Wizard - Page 1 of 10"
   ClientHeight    =   5055
   ClientLeft      =   45
   ClientTop       =   360
   ClientWidth     =   7230
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5055
   ScaleWidth      =   7230
   StartUpPosition =   3  'Windows Default
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   2
      Left            =   2400
      TabIndex        =   4
      Top             =   0
      Width           =   4695
      Begin VB.ComboBox cmbPartySize 
         Height          =   315
         Left            =   180
         Style           =   2  'Dropdown List
         TabIndex        =   71
         Top             =   3480
         Width           =   1620
      End
      Begin VB.ComboBox cmbPartyAvgLevel 
         Height          =   315
         Left            =   2880
         Style           =   2  'Dropdown List
         TabIndex        =   70
         Top             =   3480
         Width           =   1620
      End
      Begin VB.TextBox txtTomeComments 
         Height          =   1275
         Left            =   180
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   68
         Top             =   1920
         Width           =   4335
      End
      Begin VB.OptionButton optTomeSize 
         Caption         =   "Huge"
         Height          =   255
         Index           =   3
         Left            =   3540
         TabIndex        =   67
         Top             =   4020
         Width           =   915
      End
      Begin VB.OptionButton optTomeSize 
         Caption         =   "Large"
         Height          =   255
         Index           =   2
         Left            =   2580
         TabIndex        =   66
         Top             =   4020
         Width           =   915
      End
      Begin VB.OptionButton optTomeSize 
         Caption         =   "Medium"
         Height          =   255
         Index           =   1
         Left            =   1380
         TabIndex        =   65
         Top             =   4020
         Width           =   915
      End
      Begin VB.OptionButton optTomeSize 
         Caption         =   "Small"
         Height          =   255
         Index           =   0
         Left            =   360
         TabIndex        =   63
         Top             =   4020
         Width           =   915
      End
      Begin VB.TextBox txtTomeName 
         Height          =   285
         Left            =   180
         TabIndex        =   5
         Top             =   1380
         Width           =   4275
      End
      Begin VB.Label Label6 
         Caption         =   "Party Size"
         Height          =   195
         Left            =   180
         TabIndex        =   73
         Top             =   3240
         Width           =   1395
      End
      Begin VB.Label Label5 
         Caption         =   "Party Avg Level"
         Height          =   195
         Left            =   2880
         TabIndex        =   72
         Top             =   3240
         Width           =   1395
      End
      Begin VB.Label Label2 
         Caption         =   "Comments for the Tome"
         Height          =   195
         Left            =   180
         TabIndex        =   69
         Top             =   1680
         Width           =   3555
      End
      Begin VB.Label Label10 
         Alignment       =   2  'Center
         Caption         =   "Tome Size"
         Height          =   195
         Left            =   180
         TabIndex        =   64
         Top             =   3780
         Width           =   4335
      End
      Begin VB.Label Label3 
         Caption         =   $"Uber Wizard.frx":0000
         Height          =   795
         Left            =   180
         TabIndex        =   7
         Top             =   240
         Width           =   4395
      End
      Begin VB.Label Label1 
         Caption         =   "Name for the Tome"
         Height          =   195
         Left            =   180
         TabIndex        =   6
         Top             =   1140
         Width           =   3555
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   4
      Left            =   2400
      TabIndex        =   26
      Top             =   0
      Width           =   4695
      Begin VB.Frame Frame3 
         Caption         =   "Number of Encounters:"
         Height          =   615
         Left            =   240
         TabIndex        =   33
         Top             =   2700
         Width           =   4215
         Begin VB.OptionButton optMapSize 
            Caption         =   ">48"
            Height          =   255
            Index           =   8
            Left            =   3420
            TabIndex        =   54
            Top             =   240
            Width           =   645
         End
         Begin VB.OptionButton optMapSize 
            Caption         =   "32-48"
            Height          =   255
            Index           =   7
            Left            =   2580
            TabIndex        =   37
            Top             =   240
            Width           =   705
         End
         Begin VB.OptionButton optMapSize 
            Caption         =   "16-32"
            Height          =   255
            Index           =   6
            Left            =   1740
            TabIndex        =   36
            Top             =   240
            Width           =   765
         End
         Begin VB.OptionButton optMapSize 
            Caption         =   "8-16"
            Height          =   255
            Index           =   5
            Left            =   960
            TabIndex        =   35
            Top             =   240
            Value           =   -1  'True
            Width           =   885
         End
         Begin VB.OptionButton optMapSize 
            Caption         =   "1-8"
            Height          =   255
            Index           =   4
            Left            =   180
            TabIndex        =   34
            Top             =   240
            Width           =   705
         End
      End
      Begin VB.Frame Frame2 
         Caption         =   "Size :"
         Height          =   615
         Left            =   240
         TabIndex        =   28
         Top             =   1800
         Width           =   4215
         Begin VB.OptionButton optMapSize 
            Caption         =   "Small"
            Height          =   255
            Index           =   0
            Left            =   180
            TabIndex        =   32
            Top             =   240
            Width           =   705
         End
         Begin VB.OptionButton optMapSize 
            Caption         =   "Medium"
            Height          =   255
            Index           =   1
            Left            =   1140
            TabIndex        =   31
            Top             =   240
            Value           =   -1  'True
            Width           =   885
         End
         Begin VB.OptionButton optMapSize 
            Caption         =   "Large"
            Height          =   255
            Index           =   2
            Left            =   2280
            TabIndex        =   30
            Top             =   240
            Width           =   765
         End
         Begin VB.OptionButton optMapSize 
            Caption         =   "Huge"
            Height          =   255
            Index           =   3
            Left            =   3300
            TabIndex        =   29
            Top             =   240
            Width           =   765
         End
      End
      Begin VB.Label lblMapSize 
         Caption         =   $"Uber Wizard.frx":00D6
         Height          =   915
         Left            =   180
         TabIndex        =   27
         Top             =   180
         Width           =   4395
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   5
      Left            =   2400
      TabIndex        =   50
      Top             =   0
      Width           =   4695
      Begin VB.ComboBox cmbThemes 
         Height          =   315
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   57
         Top             =   840
         Width           =   4335
      End
      Begin VB.TextBox txtThemes 
         BackColor       =   &H8000000B&
         Height          =   1275
         Left            =   180
         Locked          =   -1  'True
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   52
         Text            =   "Uber Wizard.frx":017E
         Top             =   2940
         Width           =   4335
      End
      Begin VB.ListBox lstThemes 
         Height          =   1635
         ItemData        =   "Uber Wizard.frx":02C5
         Left            =   180
         List            =   "Uber Wizard.frx":02DE
         Sorted          =   -1  'True
         Style           =   1  'Checkbox
         TabIndex        =   51
         Top             =   1200
         Width           =   4335
      End
      Begin VB.Label lblThemes 
         Caption         =   "We're work on the Map Blah-de-blah. You can pick one or more Themes to flesh it out."
         Height          =   615
         Left            =   180
         TabIndex        =   53
         Top             =   240
         Width           =   4395
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   6
      Left            =   2400
      TabIndex        =   38
      Top             =   0
      Width           =   4695
      Begin VB.ComboBox cmbStoryThemes 
         Height          =   315
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   58
         Top             =   840
         Width           =   4335
      End
      Begin VB.ListBox lstStoryThemes 
         Height          =   1635
         ItemData        =   "Uber Wizard.frx":034D
         Left            =   180
         List            =   "Uber Wizard.frx":0366
         Sorted          =   -1  'True
         Style           =   1  'Checkbox
         TabIndex        =   40
         Top             =   1200
         Width           =   4335
      End
      Begin VB.TextBox txtStoryTheme 
         BackColor       =   &H8000000B&
         Height          =   1275
         Left            =   180
         Locked          =   -1  'True
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   39
         Text            =   "Uber Wizard.frx":03D5
         Top             =   2940
         Width           =   4335
      End
      Begin VB.Label Label8 
         Caption         =   $"Uber Wizard.frx":04FB
         Height          =   615
         Left            =   180
         TabIndex        =   41
         Top             =   180
         Width           =   4395
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   0
      Left            =   2400
      TabIndex        =   8
      Top             =   0
      Width           =   4695
      Begin VB.OptionButton optFirstChoice 
         Caption         =   "Load an Existing Tome"
         Height          =   255
         Index           =   2
         Left            =   960
         TabIndex        =   12
         Top             =   3060
         Width           =   2805
      End
      Begin VB.OptionButton optFirstChoice 
         Caption         =   "Create a Tome by Hand"
         Height          =   255
         Index           =   1
         Left            =   960
         TabIndex        =   11
         Top             =   2640
         Width           =   2805
      End
      Begin VB.OptionButton optFirstChoice 
         Caption         =   "Create a Tome using the Wizard"
         Height          =   255
         Index           =   0
         Left            =   960
         TabIndex        =   9
         Top             =   2220
         Width           =   2805
      End
      Begin VB.Label Label4 
         Caption         =   $"Uber Wizard.frx":058B
         Height          =   1095
         Left            =   180
         TabIndex        =   10
         Top             =   240
         Width           =   4395
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   1
      Left            =   2400
      TabIndex        =   13
      Top             =   0
      Width           =   4695
      Begin VB.ComboBox cmbMapSet 
         Height          =   315
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   55
         Top             =   840
         Width           =   4335
      End
      Begin VB.TextBox txtMapSet 
         BackColor       =   &H8000000B&
         Height          =   1095
         Left            =   180
         Locked          =   -1  'True
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   16
         Text            =   "Uber Wizard.frx":06A8
         Top             =   2940
         Width           =   4335
      End
      Begin VB.ListBox lstMapSet 
         Height          =   1620
         ItemData        =   "Uber Wizard.frx":07CE
         Left            =   180
         List            =   "Uber Wizard.frx":07F3
         Sorted          =   -1  'True
         TabIndex        =   15
         Top             =   1200
         Width           =   4335
      End
      Begin VB.Label lblMaxInParty 
         Alignment       =   1  'Right Justify
         Caption         =   "Maximum in Party:"
         Height          =   195
         Left            =   180
         TabIndex        =   62
         Top             =   4080
         Width           =   1725
      End
      Begin VB.Label lblAvgLevel 
         Alignment       =   1  'Right Justify
         Caption         =   " with Average Level:"
         Height          =   195
         Left            =   2160
         TabIndex        =   61
         Top             =   4080
         Width           =   1785
      End
      Begin VB.Label lblMapSet 
         Caption         =   "Select a place where the adventure begins. It can be any one of the maps below."
         Height          =   615
         Left            =   180
         TabIndex        =   14
         Top             =   180
         Width           =   4395
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   3
      Left            =   2400
      TabIndex        =   20
      Top             =   0
      Width           =   4695
      Begin VB.ComboBox cmbNextMap 
         Height          =   315
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   56
         Top             =   840
         Width           =   4335
      End
      Begin VB.TextBox txtNextMap 
         BackColor       =   &H8000000B&
         Height          =   1275
         Left            =   180
         Locked          =   -1  'True
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   22
         Text            =   "Uber Wizard.frx":08C2
         Top             =   2940
         Width           =   4335
      End
      Begin VB.ListBox lstNextMap 
         Height          =   1635
         ItemData        =   "Uber Wizard.frx":09E8
         Left            =   180
         List            =   "Uber Wizard.frx":0A01
         Sorted          =   -1  'True
         Style           =   1  'Checkbox
         TabIndex        =   21
         Top             =   1200
         Width           =   4335
      End
      Begin VB.Label lblNextMap 
         Caption         =   "Now you can pick one or more of Maps to connect to your Starting Map. Just click in the box to select it."
         Height          =   555
         Left            =   180
         TabIndex        =   23
         Top             =   180
         Width           =   4395
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   9
      Left            =   2400
      TabIndex        =   17
      Top             =   0
      Width           =   4695
      Begin VB.Frame Frame1 
         Height          =   435
         Left            =   675
         TabIndex        =   19
         Top             =   2400
         Width           =   3255
         Begin VB.Shape shpTomeComplete 
            BackColor       =   &H000000FF&
            BackStyle       =   1  'Opaque
            BorderStyle     =   0  'Transparent
            Height          =   255
            Left            =   45
            Top             =   135
            Width           =   3160
         End
      End
      Begin VB.Label lblBuildTome 
         Alignment       =   2  'Center
         Caption         =   "I'm working on your Tome...."
         Height          =   615
         Left            =   120
         TabIndex        =   18
         Top             =   1440
         Width           =   4395
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   8
      Left            =   2400
      TabIndex        =   46
      Top             =   0
      Width           =   4695
      Begin VB.ComboBox cmbItems 
         Height          =   315
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   60
         Top             =   840
         Width           =   4335
      End
      Begin VB.ListBox lstItems 
         Height          =   1635
         ItemData        =   "Uber Wizard.frx":0A70
         Left            =   180
         List            =   "Uber Wizard.frx":0A89
         Sorted          =   -1  'True
         Style           =   1  'Checkbox
         TabIndex        =   48
         Top             =   1200
         Width           =   4335
      End
      Begin VB.TextBox txtItems 
         BackColor       =   &H8000000B&
         Height          =   1275
         Left            =   180
         Locked          =   -1  'True
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   47
         Text            =   "Uber Wizard.frx":0AF8
         Top             =   2940
         Width           =   4335
      End
      Begin VB.Label Label7 
         Caption         =   "If you want to add one or more special items to your Tome, just pick from the list below!"
         Height          =   555
         Left            =   180
         TabIndex        =   49
         Top             =   180
         Width           =   4395
      End
   End
   Begin VB.Frame fraUberWizard 
      Height          =   4395
      Index           =   7
      Left            =   2400
      TabIndex        =   42
      Top             =   0
      Width           =   4695
      Begin VB.ComboBox cmbCreatures 
         Height          =   315
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   59
         Top             =   840
         Width           =   4335
      End
      Begin VB.TextBox txtCreatures 
         BackColor       =   &H8000000B&
         Height          =   1275
         Left            =   180
         Locked          =   -1  'True
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   44
         Text            =   "Uber Wizard.frx":0C1E
         Top             =   2940
         Width           =   4335
      End
      Begin VB.ListBox lstCreatures 
         Height          =   1635
         ItemData        =   "Uber Wizard.frx":0D44
         Left            =   180
         List            =   "Uber Wizard.frx":0D5D
         Sorted          =   -1  'True
         Style           =   1  'Checkbox
         TabIndex        =   43
         Top             =   1200
         Width           =   4335
      End
      Begin VB.Label Label9 
         Caption         =   $"Uber Wizard.frx":0DCC
         Height          =   555
         Left            =   180
         TabIndex        =   45
         Top             =   180
         Width           =   4395
      End
   End
   Begin VB.Frame fraPause 
      Height          =   4395
      Left            =   2400
      TabIndex        =   24
      Top             =   0
      Width           =   4695
      Begin VB.Label lblPause 
         Alignment       =   2  'Center
         AutoSize        =   -1  'True
         Height          =   195
         Left            =   255
         TabIndex        =   25
         Top             =   2220
         Width           =   4215
         WordWrap        =   -1  'True
      End
   End
   Begin VB.CommandButton btnFinish 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Finish"
      Height          =   315
      Left            =   6000
      TabIndex        =   3
      Top             =   4620
      Width           =   1095
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   2400
      TabIndex        =   2
      Top             =   4620
      Width           =   1095
   End
   Begin VB.CommandButton btnBack 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "< Back"
      Enabled         =   0   'False
      Height          =   315
      Left            =   3600
      TabIndex        =   1
      Top             =   4620
      Width           =   1095
   End
   Begin VB.CommandButton btnNext 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Next >"
      Height          =   315
      Left            =   4800
      TabIndex        =   0
      Top             =   4620
      Width           =   1095
   End
   Begin VB.Image imgWizardPic 
      BorderStyle     =   1  'Fixed Single
      Height          =   4335
      Index           =   0
      Left            =   105
      Picture         =   "Uber Wizard.frx":0E5D
      Top             =   90
      Width           =   2175
   End
   Begin VB.Image imgWizardPic 
      BorderStyle     =   1  'Fixed Single
      Height          =   4335
      Index           =   3
      Left            =   105
      Picture         =   "Uber Wizard.frx":7ABE
      Top             =   90
      Width           =   2175
   End
   Begin VB.Image imgWizardPic 
      BorderStyle     =   1  'Fixed Single
      Height          =   4335
      Index           =   2
      Left            =   105
      Picture         =   "Uber Wizard.frx":D84A
      Top             =   90
      Width           =   2175
   End
   Begin VB.Image imgWizardPic 
      BorderStyle     =   1  'Fixed Single
      Height          =   4335
      Index           =   1
      Left            =   105
      Picture         =   "Uber Wizard.frx":12A20
      Top             =   90
      Width           =   2175
   End
End
Attribute VB_Name = "frmUberWizard"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Public UberWiz As UberWizard
Dim UberIndex As Integer
Dim LibLen As Integer

Const UberMax As Integer = 9

Private Sub BuildTome()
    Dim c As Integer, i As Integer, k As Integer, j As Integer, TimeFrag As Double, TotalTime As Double
    Dim MapSketchX As MapSketch, ThemeSketchX As ThemeSketch, TomeSketchX As TomeSketch
    Dim TomeX As Tome, AreaX As Area, PlotX As Plot, MapX As Map, EncounterX As Encounter
    Dim EntryPointX As EntryPoint, ThemeX As Theme, CreatureX As Creature, ItemX As Item
    Dim TriggerX As Trigger, JournalX As Factoid, FactoidX As Factoid
    Dim CreatureZ As Creature, ItemZ As Item
    Screen.MousePointer = 11
    ' Configure new Tome
    Set frmMDI.Tome = New Tome
    Set TomeX = frmMDI.Tome
    TomeX.Name = UberWiz.TomeName
    TomeX.Comments = UberWiz.TomeComments
    TomeX.AreaIndex = UberWiz.AreaIndex
    TomeX.MapIndex = UberWiz.MapIndex
    TomeX.EntryIndex = UberWiz.EntryIndex
    ' Set up real number in Party based on selected rage
'    Select Case UberWiz.TomePartySize
'        Case 0
'            TomeX.PartySize = 1
'        Case 1
'            TomeX.PartySize = 3
'        Case 2
'            TomeX.PartySize = 6
'        Case 3
'            TomeX.PartySize = 9
'    End Select
    TomeX.PartySize = 9
    ' Set up real average level based on selected average level
    Select Case UberWiz.TomePartyAvgLevel
        Case 0
            TomeX.PartyAvgLevel = 2
        Case 1
            TomeX.PartyAvgLevel = 5
        Case 2
            TomeX.PartyAvgLevel = 9
        Case 3
            TomeX.PartyAvgLevel = 12
    End Select
    UberWiz.MainMap.PartySize = UberWiz.TomePartySize
    UberWiz.MainMap.PartyAvgLevel = UberWiz.TomePartyAvgLevel
    ' Copy Tome Creatures, Triggers, Journals and Factoids (if have them)
    If UberWiz.MainMap.TomeIndex > 0 Then
        Set TomeSketchX = UberWiz.TomeSketchs("T" & UberWiz.MainMap.TomeIndex)
        For Each CreatureX In TomeSketchX.Creatures
            TomeX.AddCreature.Copy CreatureX
        Next CreatureX
        For Each TriggerX In TomeSketchX.Triggers
            TomeX.AddTrigger.Copy TriggerX
        Next TriggerX
        For Each JournalX In TomeSketchX.Journals
            TomeX.AddJournal.Copy JournalX
        Next JournalX
        For Each FactoidX In TomeSketchX.Factoids
            TomeX.AddFactoid.Copy FactoidX
        Next FactoidX
    End If
    ' Connect Maps
    lblBuildTome.Caption = "Redefining Linear Spline Data...."
    TotalTime = 0
    ShowComplete TotalTime
    modDungeonMaker.UberWizConnectMap UberWiz, UberWiz.MainMap, UberWiz.TotalSize, 0, 0
    ' Loop and estimate time
    c = 1
    For Each MapSketchX In UberWiz.MapSketchs
        If MapSketchX.IsUsed = True Then
            c = c + 2
        End If
    Next MapSketchX
    TimeFrag = (100 / c)
    ' Copy Major Theme, Quest Themes, Creatures and Items
    lblBuildTome.Caption = "Scattering Quests...."
    modDungeonMaker.UberWizScatterQuests UberWiz
    lblBuildTome.Refresh
    TotalTime = TotalTime + TimeFrag
    ShowComplete TotalTime
    ' Make Maps
    Set AreaX = TomeX.AddArea
    For Each MapSketchX In UberWiz.MapSketchs
        If MapSketchX.IsUsed = True Then
            lblBuildTome.Caption = "Constructing " & MapSketchX.MapName & "...."
            lblBuildTome.Refresh
            TotalTime = TotalTime + TimeFrag
            ShowComplete TotalTime
            modDungeonMaker.UberWizMakeMap UberWiz, MapSketchX, AreaX
        End If
    Next MapSketchX
    ' Fill Maps
    For Each MapX In AreaX.Plot.Maps
        lblBuildTome.Caption = "Filling " & MapX.Name & "...."
        lblBuildTome.Refresh
        TotalTime = TotalTime + TimeFrag
        ShowComplete TotalTime
        modDungeonMaker.FillMap MapX
    Next MapX
    frmMDI.ShowTome frmMDI.Tome
    lblBuildTome.Caption = "All done!"
    lblBuildTome.Refresh
    Screen.MousePointer = 0
End Sub

Private Sub ShowComplete(AsPercent As Double)
    shpTomeComplete.Width = Greatest(Least(3160 * (AsPercent / 100), 3160), 0)
    shpTomeComplete.Refresh
End Sub

Private Sub ShowNextMap(Index As Integer)
    txtNextMap.Text = UberWiz.MapSketchs("M" & Index).MapComments
    If Len(txtNextMap.Text) < 1 Then
        txtNextMap.Text = "No map comments available."
    End If
End Sub

Private Sub ShowMainMap(Index As Integer)
    Dim MapSketchX As MapSketch
    Set MapSketchX = UberWiz.MapSketchs("M" & Index)
    txtMapSet.Text = MapSketchX.MapComments
    If MapSketchX.TomeIndex > 0 Then
        lblMaxInParty.Caption = "Maximum in Party: " & UberWiz.TomeSketchs("T" & MapSketchX.TomeIndex).PartySize
        lblAvgLevel.Caption = "with Average Level: " & UberWiz.TomeSketchs("T" & MapSketchX.TomeIndex).PartyAvgLevel
    Else
        lblMaxInParty.Caption = ""
        lblAvgLevel.Caption = ""
    End If
    If Len(txtMapSet.Text) < 1 Then
        txtMapSet.Text = "No map comments available."
    End If
End Sub

Private Sub ShowTheme(Index As Integer)
    txtThemes.Text = UberWiz.ThemeSketchs("R" & Index).Comments
    If Len(txtThemes.Text) < 1 Then
        txtThemes.Text = "No theme comments available."
    End If
End Sub

Private Sub ShowStoryTheme(Index As Integer)
    txtStoryTheme.Text = UberWiz.ThemeSketchs("R" & Index).Comments
    If Len(txtStoryTheme.Text) < 1 Then
        txtStoryTheme.Text = "No theme comments available."
    End If
End Sub

Private Sub ShowCreature(Index As Integer)
    txtCreatures.Text = UberWiz.Creatures("X" & Index).Comments
    If Len(txtCreatures.Text) < 1 Then
        txtCreatures.Text = "No Creature comments available."
    End If
End Sub

Private Sub ShowItem(Index As Integer)
    txtItems.Text = UberWiz.Items("I" & Index).Comments
    If Len(txtItems.Text) < 1 Then
        txtItems.Text = "No Item comments available."
    End If
End Sub

Public Sub InitGame()
    UberIndex = -1
    optFirstChoice(2).Value = True
    MoveThruWizard 1
    LibLen = Len(App.Path & "\library\") + 1
    ' Party Size
    cmbPartySize.AddItem "Solo"
    cmbPartySize.ItemData(cmbPartySize.NewIndex) = 0
    cmbPartySize.AddItem "1-3"
    cmbPartySize.ItemData(cmbPartySize.NewIndex) = 1
    cmbPartySize.AddItem "4-6"
    cmbPartySize.ItemData(cmbPartySize.NewIndex) = 2
    cmbPartySize.AddItem "7-9"
    cmbPartySize.ItemData(cmbPartySize.NewIndex) = 3
    ' Party Avg Level
    cmbPartyAvgLevel.AddItem "1-3"
    cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.NewIndex) = 0
    cmbPartyAvgLevel.AddItem "4-6"
    cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.NewIndex) = 1
    cmbPartyAvgLevel.AddItem "7-10"
    cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.NewIndex) = 2
    cmbPartyAvgLevel.AddItem "10+"
    cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.NewIndex) = 3
End Sub

Private Sub InitUberWiz()
    Dim c As Integer, i As Integer
    Dim TomeX As Tome, AreaX As Area, MapX As Map, ThemeX As Theme
    Dim EncounterX As Encounter, CreatureX As Creature, ItemX As Item
    Dim TomeSketchX As TomeSketch, MapSketchX As MapSketch, ThemeSketchX As ThemeSketch
    Dim EntryPointX As EntryPoint
    ' Que up all possible Tomes and corresponding Maps
    Screen.MousePointer = 11
    fraPause.ZOrder 0
    frmUberWizard.Refresh
    Set UberWiz = New UberWizard
    ' Load Tomes and Maps
    ShowMessage "Scanning Library Maps...."
    modDungeonMaker.InitUberWizMaps UberWiz
    ' List Maps
    cmbMapSet.Clear
    cmbMapSet.AddItem "<All>"
    For Each MapSketchX In UberWiz.MapSketchs
        If MapSketchX.IsMainMap = True Then
            ' Put in the combo box (if not already there)
            For c = 0 To cmbMapSet.ListCount
                If cmbMapSet.List(c) = Mid(ClipPath(MapSketchX.FullPath), LibLen) Then
                    Exit For
                End If
            Next c
            If c > cmbMapSet.ListCount Then
                cmbMapSet.AddItem Mid(ClipPath(MapSketchX.FullPath), LibLen)
            End If
        End If
    Next MapSketchX
    ' Load up Themes
    ShowMessage "Scanning Library Themes...."
    modDungeonMaker.InitUberWizThemes UberWiz
    ' List Themes
    cmbThemes.Clear
    cmbThemes.AddItem "<All>"
    cmbStoryThemes.Clear
    cmbStoryThemes.AddItem "<All>"
    For Each ThemeSketchX In UberWiz.ThemeSketchs
        ' Put in the combo box (if not already there)
        If ThemeSketchX.IsMajorTheme = False And ThemeSketchX.IsQuest = False Then
            For i = 0 To cmbThemes.ListCount
                If cmbThemes.List(i) = Mid(ClipPath(ThemeSketchX.FullPath), LibLen) Then
                    Exit For
                End If
            Next i
            If i > cmbThemes.ListCount Then
                cmbThemes.AddItem Mid(ClipPath(ThemeSketchX.FullPath), LibLen)
            End If
        Else
            For i = 0 To cmbStoryThemes.ListCount
                If cmbStoryThemes.List(i) = Mid(ClipPath(ThemeSketchX.FullPath), LibLen) Then
                    Exit For
                End If
            Next i
            If i > cmbStoryThemes.ListCount Then
                cmbStoryThemes.AddItem Mid(ClipPath(ThemeSketchX.FullPath), LibLen)
            End If
        End If
    Next ThemeSketchX
    ' Load up Creatures
    ShowMessage "Scanning Library Creatures...."
    modDungeonMaker.InitUberWizCreatures UberWiz
    ' List Creatures
    cmbCreatures.Clear
    cmbCreatures.AddItem "<All>"
    For Each CreatureX In UberWiz.Creatures
        ' Plop in the combo box
        For i = 0 To cmbCreatures.ListCount
            If cmbCreatures.List(i) = Mid(ClipPath(CreatureX.PictureFile), LibLen) Then
                Exit For
            End If
        Next i
        If i > cmbCreatures.ListCount Then
            cmbCreatures.AddItem Mid(ClipPath(CreatureX.PictureFile), LibLen)
        End If
    Next CreatureX
    ' Load up Items
    ShowMessage "Scanning Library Items...."
    modDungeonMaker.InitUberWizItems UberWiz
    ' List Items
    cmbItems.Clear
    cmbItems.AddItem "<All>"
    For Each ItemX In UberWiz.Items
        ' Plop in the combo box
        For i = 0 To cmbItems.ListCount
            If cmbItems.List(i) = Mid(ClipPath(ItemX.PictureFile), LibLen) Then
                Exit For
            End If
        Next i
        If i > cmbItems.ListCount Then
            cmbItems.AddItem Mid(ClipPath(ItemX.PictureFile), LibLen)
        End If
    Next ItemX
    Screen.MousePointer = 0
End Sub

Private Sub MoveThruWizard(Direction As Integer)
     Dim c As Integer
    Dim TomeSketchX As TomeSketch, MapSketchX As MapSketch, EntryPointX As EntryPoint
    Dim ThemeSketchX As ThemeSketch, CreatureX As Creature, ItemX As Item
    UberIndex = UberIndex + Direction
    ' Check to see if back up over Map Size and Themes
    If UberIndex = 5 And Direction = -1 Then
        UberIndex = 3
    End If
    ' UberIndex is now at the frame to display
    Select Case UberIndex
        Case 0  ' Options for UberWizard
            imgWizardPic(0).ZOrder 0
        Case 1  ' Choose Starting Tome
            If optFirstChoice(1).Value = True Then
                CloseForm
                Exit Sub
            ElseIf optFirstChoice(2).Value = True Then
                CloseForm
                frmMDI.OpenTome
                Exit Sub
            ElseIf Direction = 1 Then
                InitUberWiz
                imgWizardPic(1).ZOrder 0
                UberWiz.MainMapIndex = 0
                cmbMapSet.ListIndex = 0
            End If
        Case 2  ' Edit Name of Tome
            ' Unselect all Maps
            For Each MapSketchX In UberWiz.MapSketchs
                MapSketchX.IsSelected = False
            Next MapSketchX
            SetMainMap
            ' Set the default Name, Comments and Levels
            If UberWiz.MainMap.TomeIndex > 0 Then
                Set TomeSketchX = UberWiz.TomeSketchs("T" & UberWiz.MainMap.TomeIndex)
                txtTomeName.Text = TomeSketchX.Name
                txtTomeComments.Text = TomeSketchX.Comments
                Select Case TomeSketchX.PartySize
                    Case 0 To 1
                        cmbPartySize.ListIndex = 0
                    Case 1 To 3
                        cmbPartySize.ListIndex = 1
                    Case 4 To 6
                        cmbPartySize.ListIndex = 2
                    Case Else
                        cmbPartySize.ListIndex = 3
                End Select
                Select Case TomeSketchX.PartyAvgLevel
                    Case 0 To 3
                        cmbPartyAvgLevel.ListIndex = 0
                    Case 4 To 6
                        cmbPartyAvgLevel.ListIndex = 1
                    Case 7 To 10
                        cmbPartyAvgLevel.ListIndex = 2
                    Case Else
                        cmbPartyAvgLevel.ListIndex = 3
                End Select
                optTomeSize(1).Value = True ' Medium
            Else
                txtTomeName.Text = "Tome Wizard Adventure"
                txtTomeComments.Text = ""
                cmbPartySize.ListIndex = 1
                cmbPartyAvgLevel.ListIndex = 0
            End If
        Case 3  ' Choose Additional Maps
            UberWiz.TomeName = txtTomeName.Text
            UberWiz.TomeComments = txtTomeComments.Text
            UberWiz.TomePartySize = cmbPartySize.ListIndex
            UberWiz.TomePartyAvgLevel = cmbPartyAvgLevel.ListIndex
            For c = 0 To 3
                If optTomeSize(c).Value = True Then
                    Select Case c
                        Case 0  ' Small / 8,000 Sq
                            UberWiz.TotalSize = 10000 - Int(Rnd * 4000)
                        Case 1  ' Medium / 20,000 Sq
                            UberWiz.TotalSize = 25000 - Int(Rnd * 10000)
                        Case 2  ' Large / 40,000 Sq
                            UberWiz.TotalSize = 45000 - Int(Rnd * 10000)
                        Case 3  ' Huge / 60,000+
                            UberWiz.TotalSize = 70000 - Int(Rnd * 20000)
                    End Select
                    Exit For
                End If
            Next c
        Case 4  ' Choose Size and Encounter Count for the Map (if applicable)
            ' Find the next Map to work on
            If NextMapTemplate = True Then
                ' If doesn't require a random size then skip this part
                If UberWiz.MakingMap.GenerateUponEntry = False Then
                    MoveThruWizard 1
                    Exit Sub
                Else
                    lblMapSize.Caption = "We're working on the " & UberWiz.MakingMap.MapName & _
                        " map. You need to decide how big the Map will be, how many Encounters it should have (those are places where you find Monsters and Treasures) and a few Themes for it."
                End If
            Else
                ' If no more Maps to size and theme, then skip to Story Themes
                MoveThruWizard 2
                Exit Sub
            End If
        Case 5 ' Choose Themes for the Map
            If UberWiz.MakingMap.Size = 0 Then
                ' Set the Map Size
                For c = 0 To 8
                    If optMapSize(c).Value = True Then
                        If c < 4 Then
                            Select Case c
                                Case 0  ' Small
                                    UberWiz.MakingMap.Size = 1
                                    UberWiz.MakingMap.TotalSize = 256 + Int(Rnd * 1024)
                                Case 1  ' Medium
                                    UberWiz.MakingMap.Size = 2
                                    UberWiz.MakingMap.TotalSize = 1024 + Int(Rnd * 4096)
                                Case 2  ' Large
                                    UberWiz.MakingMap.Size = 3
                                    UberWiz.MakingMap.TotalSize = 4096 + Int(Rnd * 16384)
                                Case Else   ' Huge
                                    UberWiz.MakingMap.Size = 4
                                    UberWiz.MakingMap.TotalSize = 16384 + CLng(Rnd * 65536)
                            End Select
                        Else
                            UberWiz.MakingMap.EncounterCount = c - 3
                        End If
                    End If
                Next c
            End If
            ' List Themes to select
            lblThemes.Caption = "We're working on the '" & _
                UberWiz.MakingMap.MapName & "' map. You need to pick one or more Themes to fill it out."
            cmbThemes.ListIndex = 0
            ListThemes 0
        Case 6  ' Choose Story Themes for Tome
            imgWizardPic(2).ZOrder 0
            If Direction = 1 Then
                modDungeonMaker.UberWizCopyThemes UberWiz, UberWiz.MakingMap
                If NextMapTemplate = True Then
                    UberIndex = 4
                    MoveThruWizard 0
                    Exit Sub
                End If
            End If
            ' List Story Themes to select
            cmbStoryThemes.ListIndex = 0
            ListStoryThemes 0
        Case 7  ' Choose Creatures for Tome
            For Each CreatureX In UberWiz.Creatures
                CreatureX.IsSelected = False
            Next CreatureX
            cmbCreatures.ListIndex = 0
            ListCreatures 0
        Case 8  ' Choose Items for Tome
            For Each ItemX In UberWiz.Items
                ItemX.IsSelected = False
            Next ItemX
            cmbItems.ListIndex = 0
            ListItems 0
        Case 9  ' Build the Tome
            imgWizardPic(3).ZOrder 0
            fraUberWizard(9).ZOrder 0
            frmUberWizard.Refresh
            BuildTome
    End Select
    fraUberWizard(UberIndex).ZOrder 0
    btnNext.Enabled = (UberIndex < UberMax)
    btnBack.Enabled = (UberIndex > 0)
    Me.Caption = "Tome Wizard: Page " & Format(UberIndex + 1) & " of " & Format(UberMax + 1)
    fraUberWizard(UberIndex).ZOrder 0
End Sub

Private Sub cmbCreatures_Click()
    If cmbCreatures.ListIndex > -1 Then
        ListCreatures cmbCreatures.ListIndex
    End If
End Sub

Private Sub cmbItems_Click()
    If cmbItems.ListIndex > -1 Then
        ListItems cmbItems.ListIndex
    End If
End Sub

Private Sub cmbMapSet_Click()
    If cmbMapSet.ListIndex > -1 Then
        ListMainMaps cmbMapSet.ListIndex
    End If
End Sub

Private Sub cmbNextMap_Click()
    If cmbNextMap.ListIndex > -1 Then
        ListNextMaps cmbNextMap.ListIndex
    End If
End Sub

Private Sub CloseForm()
    Set UberWiz = Nothing
    Unload Me
End Sub

Private Sub ListMainMaps(Index As Integer)
    Dim MapSketchX As MapSketch
    lstMapSet.Clear
    ' List out Maps that can be used for Main Maps
    For Each MapSketchX In UberWiz.MapSketchs
        If MapSketchX.IsMainMap = True And (Mid(ClipPath(MapSketchX.FullPath), LibLen) = cmbMapSet.List(Index) Or cmbMapSet.List(Index) = "<All>") Then
            lstMapSet.AddItem MapSketchX.MapName
            lstMapSet.ItemData(lstMapSet.NewIndex) = MapSketchX.Index
        End If
    Next MapSketchX
    ' If couldn't find any Maps, then can only create one
    If lstMapSet.ListCount > 0 Then
        lstMapSet.ListIndex = 0
    End If
End Sub

Private Sub ListNextMaps(Index As Integer)
    Dim MapSketchX As MapSketch
    ' List out Maps that can be used for Next Maps
    lstNextMap.Clear
    For Each MapSketchX In UberWiz.MapSketchs
        If MapSketchX.IsUsed = False And (Mid(ClipPath(MapSketchX.FullPath), LibLen) = cmbNextMap.List(Index) Or cmbNextMap.List(Index) = "<All>") Then
            lstNextMap.AddItem MapSketchX.MapName
            lstNextMap.ItemData(lstNextMap.NewIndex) = MapSketchX.Index
            lstNextMap.Selected(lstNextMap.NewIndex) = MapSketchX.IsSelected
        End If
    Next MapSketchX
    ' If couldn't find any Maps, then can only create one
    If lstNextMap.ListCount > 0 Then
        lstNextMap.ListIndex = 0
        ShowNextMap lstNextMap.ItemData(0)
    End If
End Sub

Private Sub ListStoryThemes(Index As Integer)
    Dim ThemeSketchX As ThemeSketch
    ' List out Themes
    lstStoryThemes.Clear
    For Each ThemeSketchX In UberWiz.ThemeSketchs
        If ThemeSketchX.IsMajorTheme = True Or ThemeSketchX.IsQuest = True And (Mid(ClipPath(ThemeSketchX.FullPath), LibLen) = cmbStoryThemes.List(Index) Or cmbStoryThemes.List(Index) = "<All>") Then
            If ThemeSketchX.IsMajorTheme = True Then
                lstStoryThemes.AddItem ThemeSketchX.Name & " (Major)"
            Else
                lstStoryThemes.AddItem ThemeSketchX.Name
            End If
            lstStoryThemes.ItemData(lstStoryThemes.NewIndex) = ThemeSketchX.Index
            lstStoryThemes.Selected(lstStoryThemes.NewIndex) = ThemeSketchX.IsSelected
        End If
    Next ThemeSketchX
    ' If couldn't find any Themes, then can only create one
    If lstStoryThemes.ListCount > 0 Then
        lstStoryThemes.ListIndex = 0
        ShowStoryTheme lstStoryThemes.ItemData(0)
    End If
End Sub

Private Sub ListThemes(Index As Integer)
    Dim ThemeSketchX As ThemeSketch
    ' List out Themes
    lstThemes.Clear
    For Each ThemeSketchX In UberWiz.ThemeSketchs
        If ThemeSketchX.IsMajorTheme = False And ThemeSketchX.IsQuest = False And (Mid(ClipPath(ThemeSketchX.FullPath), LibLen) = cmbThemes.List(Index) Or cmbThemes.List(Index) = "<All>") Then
            lstThemes.AddItem ThemeSketchX.Name
            lstThemes.ItemData(lstThemes.NewIndex) = ThemeSketchX.Index
            lstThemes.Selected(lstThemes.NewIndex) = ThemeSketchX.IsSelected
        End If
    Next ThemeSketchX
    ' If couldn't find any Themes, then can only create one
    If lstThemes.ListCount > 0 Then
        lstThemes.ListIndex = 0
        ShowTheme lstThemes.ItemData(0)
    End If
End Sub

Private Function NextMapTemplate() As Integer
    Dim MapSketchX As MapSketch
    NextMapTemplate = False
    For Each MapSketchX In UberWiz.MapSketchs
        ' If it's a Map Template, Used and doesn't have Size set, then need to set it.
        If MapSketchX.IsSelected = True Then
            If (MapSketchX.GenerateUponEntry = True And MapSketchX.Size = 0) Or MapSketchX.NeedsThemes = True Then
                UberWiz.MakingMapIndex = MapSketchX.Index
                NextMapTemplate = True
                Exit For
            End If
        End If
    Next MapSketchX
End Function

Private Sub SetMainMap()
    Dim c As Integer, i As Integer
    Dim EntryPointX As EntryPoint, MapSketchX As MapSketch
    ' Set up the MainMap
    modDungeonMaker.UberWizMainMap UberWiz, lstMapSet.ItemData(lstMapSet.ListIndex)
    ' Maps attached to the selected Main Map are Used by association
    i = Len(App.Path & "/library/") + 1
    cmbNextMap.Clear
    cmbNextMap.AddItem "<All>"
    cmbNextMap.ListIndex = 0
    For Each MapSketchX In UberWiz.MapSketchs
        If MapSketchX.IsUsed = False Then
            ' Put in the combo box (if not already there)
            For c = 0 To cmbNextMap.ListCount
                If cmbNextMap.List(c) = Mid(ClipPath(MapSketchX.FullPath), i) Then
                    Exit For
                End If
            Next c
            If c > cmbNextMap.ListCount Then
                cmbNextMap.AddItem Mid(ClipPath(MapSketchX.FullPath), i)
            End If
        End If
    Next MapSketchX
End Sub

Private Sub ListCreatures(Index As Integer)
    Dim CreatureX As Creature
    ' List out Creatures
    lstCreatures.Clear
    For Each CreatureX In UberWiz.Creatures
        If Mid(ClipPath(CreatureX.PictureFile), LibLen) = cmbCreatures.List(Index) Or cmbCreatures.List(Index) = "<All>" Then
            lstCreatures.AddItem CreatureX.Name
            lstCreatures.ItemData(lstCreatures.NewIndex) = CreatureX.Index
            lstCreatures.Selected(lstCreatures.NewIndex) = CreatureX.IsSelected
        End If
    Next CreatureX
    ' If couldn't find any Creatures, then can only create one
    If lstCreatures.ListCount > 0 Then
        lstCreatures.ListIndex = 0
        ShowCreature lstCreatures.ItemData(0)
    End If
End Sub

Private Sub ListItems(Index As Integer)
    Dim ItemX As Item
    ' List out Items
    lstItems.Clear
    For Each ItemX In UberWiz.Items
        If Mid(ClipPath(ItemX.PictureFile), LibLen) = cmbItems.List(Index) Or cmbItems.List(Index) = "<All>" Then
            lstItems.AddItem ItemX.Name
            lstItems.ItemData(lstItems.NewIndex) = ItemX.Index
            lstItems.Selected(lstItems.NewIndex) = ItemX.IsSelected
        End If
    Next ItemX
    ' If couldn't find any Items, then can only create one
    If lstItems.ListCount > 0 Then
        lstItems.ListIndex = 0
        ShowItem lstItems.ItemData(0)
    End If
End Sub

Private Sub btnBack_Click()
    MoveThruWizard -1
End Sub

Private Sub btnCancel_Click()
    CloseForm
End Sub

Private Sub btnFinish_Click()
    If UberIndex < 9 Then
        MoveThruWizard 1
        If optFirstChoice(0).Value = True Then
            modDungeonMaker.UberWizFinish UberWiz, UberIndex, True
            UberIndex = 8
            MoveThruWizard 1
        End If
    Else
        CloseForm
    End If
End Sub

Private Sub btnNext_Click()
    MoveThruWizard 1
End Sub

Private Sub ShowMessage(Text As String)
    lblPause.Caption = Text
    lblPause.Width = fraPause.Width - 75
    lblPause.Left = (fraPause.Width - lblPause.Width) / 2
    lblPause.Top = (fraPause.Height - lblPause.Height) / 2
    lblPause.Refresh
End Sub

Private Sub cmbStoryThemes_Click()
    If cmbStoryThemes.ListIndex > -1 Then
        ListStoryThemes cmbStoryThemes.ListIndex
    End If
End Sub

Private Sub cmbThemes_Click()
    If cmbThemes.ListIndex > -1 Then
        ListThemes cmbThemes.ListIndex
    End If
End Sub

Private Sub lstCreatures_Click()
    If lstCreatures.ListIndex > -1 Then
        ShowCreature lstCreatures.ItemData(lstCreatures.ListIndex)
        UberWiz.Creatures("X" & lstCreatures.ItemData(lstCreatures.ListIndex)).IsSelected = lstCreatures.Selected(lstCreatures.ListIndex)
    End If
End Sub

Private Sub lstItems_Click()
    If lstItems.ListIndex > -1 Then
        ShowItem lstItems.ItemData(lstItems.ListIndex)
        UberWiz.Items("I" & lstItems.ItemData(lstItems.ListIndex)).IsSelected = lstItems.Selected(lstItems.ListIndex)
    End If
End Sub

Private Sub lstMapSet_Click()
    If lstMapSet.ListIndex > -1 Then
        ShowMainMap lstMapSet.ItemData(lstMapSet.ListIndex)
    End If
End Sub

Private Sub lstNextMap_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    If lstNextMap.ListIndex > -1 Then
        ShowNextMap lstNextMap.ItemData(lstNextMap.ListIndex)
        UberWiz.MapSketchs("M" & lstNextMap.ItemData(lstNextMap.ListIndex)).IsSelected = lstNextMap.Selected(lstNextMap.ListIndex)
    End If
End Sub

Private Sub lstStoryThemes_Click()
    If lstStoryThemes.ListIndex > -1 Then
        ShowStoryTheme lstStoryThemes.ItemData(lstStoryThemes.ListIndex)
        UberWiz.ThemeSketchs("R" & lstStoryThemes.ItemData(lstStoryThemes.ListIndex)).IsSelected = lstStoryThemes.Selected(lstStoryThemes.ListIndex)
    End If
End Sub

Private Sub lstThemes_Click()
    If lstThemes.ListIndex > -1 Then
        ShowTheme lstThemes.ItemData(lstThemes.ListIndex)
        UberWiz.ThemeSketchs("R" & lstThemes.ItemData(lstThemes.ListIndex)).IsSelected = lstThemes.Selected(lstThemes.ListIndex)
    End If
End Sub
