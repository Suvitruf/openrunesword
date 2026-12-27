VERSION 5.00
Object = "{22D6F304-B0F6-11D0-94AB-0080C74C7E95}#1.0#0"; "MSDXM.OCX"
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.MDIForm frmMDI 
   AutoShowChildren=   0   'False
   BackColor       =   &H8000000C&
   Caption         =   "RuneSword Creator 2"
   ClientHeight    =   6465
   ClientLeft      =   1140
   ClientTop       =   1890
   ClientWidth     =   9300
   Icon            =   "Am_mdi.frx":0000
   LinkTopic       =   "MDIForm1"
   WindowState     =   2  'Maximized
   Begin ComctlLib.Toolbar tlbMenu 
      Align           =   1  'Align Top
      Height          =   420
      Left            =   0
      TabIndex        =   1
      Top             =   0
      Width           =   9300
      _ExtentX        =   16404
      _ExtentY        =   741
      ButtonWidth     =   609
      ButtonHeight    =   582
      Appearance      =   1
      ImageList       =   "imgToolBar"
      _Version        =   327682
      BeginProperty Buttons {0713E452-850A-101B-AFC0-4210102A8DA7} 
         NumButtons      =   11
         BeginProperty Button1 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   "New"
            Description     =   "New"
            Object.ToolTipText     =   "New Tome"
            Object.Tag             =   ""
            ImageKey        =   "New"
         EndProperty
         BeginProperty Button2 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   "Open"
            Description     =   "Open"
            Object.ToolTipText     =   "Open Tome"
            Object.Tag             =   ""
            ImageKey        =   "Open"
         EndProperty
         BeginProperty Button3 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   "Save"
            Description     =   "Save"
            Object.ToolTipText     =   "Save Tome"
            Object.Tag             =   ""
            ImageKey        =   "Save"
         EndProperty
         BeginProperty Button4 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   ""
            Object.Tag             =   ""
            Style           =   3
            MixedState      =   -1  'True
         EndProperty
         BeginProperty Button5 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   "Cut"
            Description     =   "Cut"
            Object.ToolTipText     =   "Cut"
            Object.Tag             =   ""
            ImageKey        =   "Cut"
         EndProperty
         BeginProperty Button6 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   "Copy"
            Description     =   "Copy"
            Object.ToolTipText     =   "Copy"
            Object.Tag             =   ""
            ImageKey        =   "Copy"
         EndProperty
         BeginProperty Button7 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   "Paste"
            Description     =   "Paste"
            Object.ToolTipText     =   "Paste"
            Object.Tag             =   ""
            ImageKey        =   "Paste"
         EndProperty
         BeginProperty Button8 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   ""
            Object.Tag             =   ""
            Style           =   3
            MixedState      =   -1  'True
         EndProperty
         BeginProperty Button9 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   "Edit"
            Description     =   "Edit"
            Object.ToolTipText     =   "Edit Properties"
            Object.Tag             =   ""
            ImageKey        =   "Edit"
         EndProperty
         BeginProperty Button10 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   ""
            Object.Tag             =   ""
            Style           =   3
            MixedState      =   -1  'True
         EndProperty
         BeginProperty Button11 {0713F354-850A-101B-AFC0-4210102A8DA7} 
            Key             =   "Run"
            Description     =   "Run"
            Object.ToolTipText     =   "Run the Tome"
            Object.Tag             =   ""
            ImageKey        =   "Run"
         EndProperty
      EndProperty
      Begin MediaPlayerCtl.MediaPlayer MediaPlayerMusic 
         Height          =   375
         Left            =   3840
         TabIndex        =   2
         Top             =   0
         Visible         =   0   'False
         Width           =   5115
         AudioStream     =   -1
         AutoSize        =   0   'False
         AutoStart       =   -1  'True
         AnimationAtStart=   -1  'True
         AllowScan       =   -1  'True
         AllowChangeDisplaySize=   -1  'True
         AutoRewind      =   0   'False
         Balance         =   0
         BaseURL         =   ""
         BufferingTime   =   5
         CaptioningID    =   ""
         ClickToPlay     =   -1  'True
         CursorType      =   0
         CurrentPosition =   -1
         CurrentMarker   =   0
         DefaultFrame    =   ""
         DisplayBackColor=   0
         DisplayForeColor=   16777215
         DisplayMode     =   0
         DisplaySize     =   4
         Enabled         =   -1  'True
         EnableContextMenu=   -1  'True
         EnablePositionControls=   -1  'True
         EnableFullScreenControls=   0   'False
         EnableTracker   =   -1  'True
         Filename        =   ""
         InvokeURLs      =   -1  'True
         Language        =   -1
         Mute            =   0   'False
         PlayCount       =   1
         PreviewMode     =   0   'False
         Rate            =   1
         SAMILang        =   ""
         SAMIStyle       =   ""
         SAMIFileName    =   ""
         SelectionStart  =   -1
         SelectionEnd    =   -1
         SendOpenStateChangeEvents=   -1  'True
         SendWarningEvents=   -1  'True
         SendErrorEvents =   -1  'True
         SendKeyboardEvents=   0   'False
         SendMouseClickEvents=   0   'False
         SendMouseMoveEvents=   0   'False
         SendPlayStateChangeEvents=   -1  'True
         ShowCaptioning  =   0   'False
         ShowControls    =   -1  'True
         ShowAudioControls=   -1  'True
         ShowDisplay     =   0   'False
         ShowGotoBar     =   0   'False
         ShowPositionControls=   -1  'True
         ShowStatusBar   =   0   'False
         ShowTracker     =   -1  'True
         TransparentAtStart=   0   'False
         VideoBorderWidth=   0
         VideoBorderColor=   0
         VideoBorder3D   =   0   'False
         Volume          =   -410
         WindowlessVideo =   0   'False
      End
   End
   Begin ComctlLib.StatusBar stbMDI 
      Align           =   2  'Align Bottom
      Height          =   315
      Left            =   0
      TabIndex        =   0
      Top             =   6150
      Width           =   9300
      _ExtentX        =   16404
      _ExtentY        =   556
      Style           =   1
      SimpleText      =   ""
      _Version        =   327682
      BeginProperty Panels {0713E89E-850A-101B-AFC0-4210102A8DA7} 
         NumPanels       =   1
         BeginProperty Panel1 {0713E89F-850A-101B-AFC0-4210102A8DA7} 
            Key             =   ""
            Object.Tag             =   ""
         EndProperty
      EndProperty
   End
   Begin MSComDlg.CommonDialog dlgFile 
      Left            =   60
      Top             =   600
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin ComctlLib.ImageList imgToolBar 
      Left            =   720
      Top             =   600
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      ImageWidth      =   16
      ImageHeight     =   16
      MaskColor       =   12632256
      _Version        =   327682
      BeginProperty Images {0713E8C2-850A-101B-AFC0-4210102A8DA7} 
         NumListImages   =   8
         BeginProperty ListImage1 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_mdi.frx":08CA
            Key             =   "New"
         EndProperty
         BeginProperty ListImage2 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_mdi.frx":09DC
            Key             =   "Open"
         EndProperty
         BeginProperty ListImage3 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_mdi.frx":0AEE
            Key             =   "Save"
         EndProperty
         BeginProperty ListImage4 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_mdi.frx":0C00
            Key             =   "Edit"
         EndProperty
         BeginProperty ListImage5 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_mdi.frx":0D12
            Key             =   "Cut"
         EndProperty
         BeginProperty ListImage6 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_mdi.frx":0E24
            Key             =   "Copy"
         EndProperty
         BeginProperty ListImage7 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_mdi.frx":0F36
            Key             =   "Paste"
         EndProperty
         BeginProperty ListImage8 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_mdi.frx":1048
            Key             =   "Run"
         EndProperty
      EndProperty
   End
   Begin VB.Menu mnuFile 
      Caption         =   "&File"
      Begin VB.Menu mnuFileNewTome 
         Caption         =   "New Tome"
         Shortcut        =   ^N
      End
      Begin VB.Menu mnuFileOpenTome 
         Caption         =   "Open Tome..."
         Shortcut        =   ^O
      End
      Begin VB.Menu mnuFileSaveTome 
         Caption         =   "Save Tome"
         Shortcut        =   ^S
      End
      Begin VB.Menu mnuFileSaveTomeAs 
         Caption         =   "Save Tome As..."
      End
      Begin VB.Menu mnuFileLine3 
         Caption         =   "-"
      End
      Begin VB.Menu mnuFileExit 
         Caption         =   "E&xit"
      End
   End
   Begin VB.Menu mnuEdit 
      Caption         =   "&Edit"
      Begin VB.Menu mnuEditProperties 
         Caption         =   "Object Properties..."
      End
      Begin VB.Menu mnuEditLine1 
         Caption         =   "-"
      End
      Begin VB.Menu mnuEditCut 
         Caption         =   "Cu&t"
         Shortcut        =   ^X
      End
      Begin VB.Menu mnuEditCopy 
         Caption         =   "&Copy"
         Shortcut        =   ^C
      End
      Begin VB.Menu mnuEditPaste 
         Caption         =   "&Paste"
         Shortcut        =   ^V
      End
      Begin VB.Menu mnuEditLine2 
         Caption         =   "-"
      End
      Begin VB.Menu mnuEditNewObj 
         Caption         =   "Object1"
         Index           =   0
      End
      Begin VB.Menu mnuEditNewObj 
         Caption         =   "Object2"
         Index           =   1
      End
      Begin VB.Menu mnuEditNewObj 
         Caption         =   "Object3"
         Index           =   2
      End
      Begin VB.Menu mnuEditNewObj 
         Caption         =   "Object4"
         Index           =   3
      End
      Begin VB.Menu mnuEditNewObj 
         Caption         =   "Object5"
         Index           =   4
      End
      Begin VB.Menu mnuEditLine3 
         Caption         =   "-"
      End
      Begin VB.Menu mnuEditLoadObj 
         Caption         =   "Object1"
         Index           =   0
      End
      Begin VB.Menu mnuEditLoadObj 
         Caption         =   "Object2"
         Index           =   1
      End
      Begin VB.Menu mnuEditLoadObj 
         Caption         =   "Object3"
         Index           =   2
      End
      Begin VB.Menu mnuEditLoadObj 
         Caption         =   "Object4"
         Index           =   3
      End
      Begin VB.Menu mnuEditLoadObj 
         Caption         =   "Object5"
         Index           =   4
      End
      Begin VB.Menu mnuEditLine4 
         Caption         =   "-"
      End
      Begin VB.Menu mnuEditSave 
         Caption         =   "Save Object to Library..."
      End
   End
   Begin VB.Menu mnuSearch 
      Caption         =   "&Search"
      Begin VB.Menu mnuSearchFind 
         Caption         =   "&Find..."
         Shortcut        =   ^F
      End
      Begin VB.Menu mnuSearchFindNext 
         Caption         =   "Find &Next"
         Shortcut        =   {F3}
      End
      Begin VB.Menu mnuSearchReplace 
         Caption         =   "&Replace..."
         Shortcut        =   ^H
      End
      Begin VB.Menu mnuSearchLine1 
         Caption         =   "-"
      End
      Begin VB.Menu mnuSearchClearBuffer 
         Caption         =   "&Clear Buffer"
      End
   End
   Begin VB.Menu mnuOptions 
      Caption         =   "&Options"
      Begin VB.Menu mnuOptionsShowEncounters 
         Caption         =   "Show All Encounters"
      End
   End
   Begin VB.Menu mnuWindow 
      Caption         =   "&Window"
      Begin VB.Menu mnuWindowHorizontally 
         Caption         =   "Tile &Horizontally"
      End
      Begin VB.Menu mnuWindowVertically 
         Caption         =   "Tile &Vertically"
      End
      Begin VB.Menu mnuWindowCascade 
         Caption         =   "&Cascade"
      End
      Begin VB.Menu mnuWindowArrangeIcons 
         Caption         =   "&Arrange Icons"
      End
   End
   Begin VB.Menu mnuHelp 
      Caption         =   "&Help"
      Begin VB.Menu mnuHelpContents 
         Caption         =   "&Contents"
         Shortcut        =   {F1}
      End
      Begin VB.Menu mnuHelpSearch 
         Caption         =   "&Search for Help On..."
      End
      Begin VB.Menu mnuHelpLine1 
         Caption         =   "-"
      End
      Begin VB.Menu mnuHelpAbout 
         Caption         =   "About RuneSword Creator"
      End
   End
End
Attribute VB_Name = "frmMDI"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Public TreeViewX As TreeView
Public ObjectListX As Collection

Public CopyBuffer As Object
Public BufferType As Byte
Public CopyBufferSet As New Collection
Public CopyBufferTags As New Collection
Const bdCopyBufferLimit As Integer = 8

Public LastNode As Integer, HoldNode As Integer

Public Dirty As Integer

Public Tome As Tome
Public Area As Area

Public OptionShowEncounters As Integer

Public Function ParseTag(Tag As String) As Integer
    Dim c As Integer
    If Right(Tag, 7) = "Graphic" Then
        ParseTag = bdEditMapGraphic
    ElseIf Right(Tag, 10) = "Encounters" Then
        ParseTag = bdEditMapEncounters
    ElseIf Right(Tag, 6) = "Themes" Then
        ParseTag = bdEditMapThemes
    ElseIf Right(Tag, 8) = "TileSets" Then
        ParseTag = bdEditMapTileSets
    ElseIf Right(Tag, 5) = "Tiles" Then
        ParseTag = bdEditMapTiles
    ElseIf Right(Tag, 11) = "EntryPoints" Then
        ParseTag = bdEditMapEntryPoints
    ElseIf Right(Tag, 5) = "Party" Then
        ParseTag = bdEditTomeParty
    ElseIf Right(Tag, 8) = "Journals" Then
        ParseTag = bdEditTomeJournals
    ElseIf Right(Tag, 8) = "Factoids" Then
        ParseTag = bdEditTomeFactoids
    ElseIf Right(Tag, 8) = "Triggers" Then
        ParseTag = bdEditTomeTriggers
    ElseIf Right(Tag, 5) = "Areas" Then
        ParseTag = bdEditTomeAreas
    ElseIf Tag = "Tome" Then
        ParseTag = bdEditTome
    Else
        For c = 1 To Len(Tag)
            If IsNumeric(Right(Tag, c)) = False Then
                Select Case Left(Right(Tag, c), 1)
                    Case "M"
                        ParseTag = bdEditMap
                    Case "E"
                        ParseTag = bdEditEncounter
                    Case "T"
                        ParseTag = bdEditTrigger
                    Case "X"
                        ParseTag = bdEditCreature
                    Case "I"
                        ParseTag = bdEditItem
                    Case "C"
                        ParseTag = bdEditConvo
                    Case "Q"
                        ParseTag = bdEditTopic
                    Case "R"
                        ParseTag = bdEditTheme
                    Case "P"
                        ParseTag = bdEditEntryPoint
                    Case "L"
                        ParseTag = bdEditTile
                    Case "W"
                        ParseTag = bdEditTileSet
                    Case "F"
                        ParseTag = bdEditFactoid
                    Case "A"
                        ParseTag = bdEditArea
                    Case "J"
                        ParseTag = bdEditJournal
                End Select
                Exit For
            End If
        Next c
    End If
End Function

Public Sub EditCopy(Tag As String)
    Dim ObjectX As Object
    Screen.MousePointer = 11
    Set ObjectX = ObjectListX(Tag)
    BufferType = ParseTag(Tag)
    Select Case BufferType
        Case bdEditMap
            Set CopyBuffer = New Map
        Case bdEditEncounter
            Set CopyBuffer = New Encounter
        Case bdEditCreature
            Set CopyBuffer = New Creature
        Case bdEditItem
            Set CopyBuffer = New Item
        Case bdEditTrigger
            Set CopyBuffer = New Trigger
        Case bdEditConvo
            Set CopyBuffer = New Conversation
        Case bdEditTopic
            Set CopyBuffer = New Topic
        Case bdEditTheme
            Set CopyBuffer = New Theme
        Case bdEditEntryPoint
            Set CopyBuffer = New EntryPoint
        Case bdEditTile
            Set CopyBuffer = New Tile
        Case bdEditTileSet
            Set CopyBuffer = New TileSet
        Case bdEditFactoid
            Set CopyBuffer = New Factoid
        Case bdEditArea
            Set CopyBuffer = New Area
        Case bdEditJournal
            Set CopyBuffer = New Journal
        Case Else
            Screen.MousePointer = 0
            Exit Sub
    End Select
    CopyBuffer.Copy ObjectX
    ' Add CopyBuffer to CopyBufferSet
    CopyBufferSet.Add Item:=CopyBuffer
    CopyBufferTags.Add Item:=Tag
    If CopyBufferSet.Count > bdCopyBufferLimit Then
        CopyBufferSet.Remove 1
        CopyBufferTags.Remove 1
    End If
    If frmSearch.Visible = True Then
        frmSearch.ReplaceList
    End If
    Screen.MousePointer = 0
End Sub

Public Sub EditCut(Tag As String)
    EditCopy Tag
    EditDelete Tag
End Sub

Public Sub EditPaste(Tag As String)
    Dim ObjectX As Object, ObjectPaste As Object
    Dim FormX As Form, c As Integer, i As Integer, Found As Integer
    Screen.MousePointer = 11
    ' Show in Open Form (if there is one)
    Select Case ParseTag(Tag)
        Case bdEditMapEncounters
            i = 10
        Case bdEditMapTiles
            i = 5
        Case bdEditMapTileSets
            i = 8
        Case bdEditMapThemes
            i = 6
        Case Else
            i = 0
    End Select
    Found = False
    For c = 0 To Forms.Count - 1
        If Forms(c).Tag = Left(Tag, Len(Tag) - i) Then
            Set FormX = Forms(c)
            Found = True
            Exit For
        End If
    Next c
    Set ObjectX = ObjectListX(Tag)
    Select Case BufferType
        Case bdEditMap
            Set ObjectPaste = Area.Plot.AddMap
            ObjectPaste.Copy CopyBuffer
            ShowMap ObjectListX, TreeViewX, ObjectPaste
        Case bdEditEncounter
            Set ObjectPaste = ObjectX.AddEncounter
            ObjectPaste.Copy CopyBuffer
            ShowEncounter ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListEncounters
            End If
        Case bdEditCreature
            Set ObjectPaste = ObjectX.AddCreature
            ObjectPaste.Copy CopyBuffer
            ShowCreature ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListCreatures
            End If
            If ParseTag(Tag) = bdEditEncounter Then
                PositionCreature ObjectListX, TreeViewX, Tag, ObjectPaste
            End If
        Case bdEditItem
            Set ObjectPaste = ObjectX.AddItem
            ObjectPaste.Copy CopyBuffer
            ShowItem ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListItems
            End If
            If ParseTag(Tag) = bdEditEncounter Then
                PositionItem ObjectListX, TreeViewX, Tag, ObjectPaste
            End If
        Case bdEditTrigger
            Set ObjectPaste = ObjectX.AddTrigger
            ObjectPaste.Copy CopyBuffer
            ShowTrigger ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListTriggers
            End If
        Case bdEditConvo
            Set ObjectPaste = ObjectX.AddConversation
            ObjectPaste.Copy CopyBuffer
            ShowConversation ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListConvos
            End If
        Case bdEditTopic
            Set ObjectPaste = ObjectX.AddTopic
            ObjectPaste.Copy CopyBuffer
            ShowTopic ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListTopics
            End If
        Case bdEditTheme
            Set ObjectPaste = ObjectX.AddTheme
            ObjectPaste.Copy CopyBuffer
            ShowTheme ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListThemes
            End If
        Case bdEditEntryPoint
            Set ObjectPaste = ObjectX.AddEntryPoint
            ObjectPaste.Copy CopyBuffer
            ShowEntryPoint ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListEntryPoints
            End If
        Case bdEditTile
            Set ObjectPaste = ObjectX.AddTile
            ObjectPaste.Copy CopyBuffer
            ShowTile ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListTiles
            End If
            ' Find Map Graphic too (if open)
            Found = False
            For c = 0 To Forms.Count - 1
                If Right(Forms(c).Tag, 7) = "Graphic" Then
                    If Left(Forms(c).Tag, Len(Forms(c).Tag) - 7) = Left(Tag, Len(Tag) - 5) Then
                        Forms(c).SetTileList
                        Exit For
                    End If
                End If
            Next c
        Case bdEditTileSet
            Set ObjectPaste = ObjectX.AddTileSet
            ObjectPaste.Copy CopyBuffer
            ShowTileSet ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListTileSets
            End If
        Case bdEditJournal
            Set ObjectPaste = ObjectX.AddJournal
            ObjectPaste.Copy CopyBuffer
            ShowJournal ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListJournals
            End If
        Case bdEditFactoid
            Set ObjectPaste = ObjectX.AddFactoid
            ObjectPaste.Copy CopyBuffer
            ShowFactoid ObjectListX, TreeViewX, Tag, ObjectPaste
            If Found = True Then
                FormX.ListFactoids
            End If
        Case bdEditArea
            Set ObjectPaste = ObjectX.AddArea
            ObjectPaste.Copy CopyBuffer
            ShowArea ObjectListX, TreeViewX, Tag, ObjectPaste
    End Select
    Screen.MousePointer = 0
    Dirty = True
End Sub

Public Sub PositionCreature(ToList As Collection, ToTree As TreeView, Tag As String, CreatureX As Creature)
    Dim MapX As Map, EncounterX As Encounter, CreatureZ As Creature
    Dim x As Integer, y As Integer, Found As Integer, c As Integer
    ReDim Spots(4) As Integer
    Set EncounterX = ToList(ToTree.Nodes(Tag).Tag)
    If InStr(Tag, "Theme") > 0 Then
        Set MapX = ToList(ToTree.Nodes(Tag).Parent.Parent.Tag)
    Else
        Set MapX = ToList(ToTree.Nodes(Tag).Parent.Tag)
    End If
    modDungeonMaker.PositionCreature MapX, EncounterX, CreatureX
End Sub

Public Sub PositionItem(ToList As Collection, ToTree As TreeView, Tag As String, ItemX As Item)
    Dim MapX As Map, EncounterX As Encounter, ItemZ As Item
    Dim x As Integer, y As Integer, Found As Integer, c As Integer
    ReDim Spots(4) As Integer
    Set EncounterX = ObjectListX(ToTree.Nodes(Tag).Tag)
    If InStr(Tag, "Theme") > 0 Then
        Set MapX = ToList(ToTree.Nodes(Tag).Parent.Parent.Tag)
    Else
        Set MapX = ToList(ToTree.Nodes(Tag).Parent.Tag)
    End If
    modDungeonMaker.PositionItem MapX, EncounterX, ItemX
End Sub

Public Sub EditLoad(Tag As String, AddType As Integer)
    Dim ObjectX As Object, ObjectEdit As Object, i As Integer
    Dim c As Integer, FormX As Form, Found As Integer, Index As Integer
    Dim FileName As String
    ' Get file from disk
    On Error Resume Next
    dlgFile.CancelError = True
    Select Case AddType
        Case bdEditMap
            dlgFile.DialogTitle = "Insert from Map Library"
            dlgFile.FileName = App.Path & "\Library\*.rsm"
            dlgFile.Filter = "Map Files (*.rsm)|*.rsm|All Files (*.*)|*.*"
        Case bdEditEncounter
            dlgFile.DialogTitle = "Insert from Encounter Library"
            dlgFile.FileName = App.Path & "\Library\*.rse"
            dlgFile.Filter = "Encounter Files (*.rse)|*.rse|All Files (*.*)|*.*"
        Case bdEditCreature
            dlgFile.DialogTitle = "Insert from Creature Library"
            dlgFile.FileName = App.Path & "\Library\*.rsc"
            dlgFile.Filter = "Creature Files (*.rsc)|*.rsc|All Files (*.*)|*.*"
        Case bdEditItem
            dlgFile.DialogTitle = "Insert from Item Library"
            dlgFile.FileName = App.Path & "\Library\*.rsi"
            dlgFile.Filter = "Item Files (*.rsi)|*.rsi|All Files (*.*)|*.*"
        Case bdEditTrigger
            dlgFile.DialogTitle = "Insert from Trigger Library"
            dlgFile.FileName = App.Path & "\Library\*.rst"
            dlgFile.Filter = "Trigger Files (*.rst)|*.rst|All Files (*.*)|*.*"
        Case bdEditConvo
            dlgFile.DialogTitle = "Insert from Conversation Library"
            dlgFile.FileName = App.Path & "\Library\*.rsq"
            dlgFile.Filter = "Conversation Files (*.rsq)|*.rsq|All Files (*.*)|*.*"
        Case bdEditTheme
            dlgFile.DialogTitle = "Insert from Theme Library"
            dlgFile.FileName = App.Path & "\Library\*.rsr"
            dlgFile.Filter = "Theme Files (*.rsr)|*.rsr|All Files (*.*)|*.*"
        Case bdEditArea
            dlgFile.DialogTitle = "Insert from Area Library"
            dlgFile.FileName = App.Path & "\Library\*.rsa"
            dlgFile.Filter = "Area Files (*.rsa)|*.rsa|All Files (*.*)|*.*"
    End Select
    dlgFile.FilterIndex = 1
    dlgFile.Flags = &H2000&
    dlgFile.ShowOpen
    If Err.Number = cdlCancel Then
        Exit Sub
    End If
    ' Show in Open Form (if there is one)
    Select Case ParseTag(Tag)
        Case bdEditMapEncounters
            i = 10
        Case bdEditMapTiles
            i = 5
        Case bdEditMapTileSets
            i = 8
        Case bdEditMapThemes
            i = 6
        Case bdEditTomeParty
            i = 5
        Case bdEditTomeJournals
            i = 8
        Case bdEditTomeTriggers
            i = 8
        Case bdEditTomeAreas
            i = 5
        Case Else
            i = 0
    End Select
    Found = False
    For c = 0 To Forms.Count - 1
        If Forms(c).Tag = Left(Tag, Len(Tag) - i) Then
            Set FormX = Forms(c)
            Found = True
            Exit For
        End If
    Next c
    ' Open file to read from
    FileName = dlgFile.FileName
    Screen.MousePointer = 11
    c = FreeFile
    Open FileName For Binary As c
    ' Add object
    Set ObjectX = ObjectListX(Tag)
    Select Case AddType
        Case bdEditMap
            Set ObjectEdit = Area.Plot.AddMap
            Index = ObjectEdit.Index
            ObjectEdit.ReadFromFile c
            ObjectEdit.Index = Index
            ShowMap ObjectListX, TreeViewX, ObjectEdit
        Case bdEditEncounter
            Set ObjectEdit = ObjectX.AddEncounter
            Index = ObjectEdit.Index
            ObjectEdit.ReadFromFile c
            ObjectEdit.Index = Index
            ShowEncounter ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListEncounters
            End If
        Case bdEditCreature
            Set ObjectEdit = ObjectX.AddCreature
            Index = ObjectEdit.Index
            ObjectEdit.ReadFromFile c
            ObjectEdit.Index = Index
            ShowCreature ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListCreatures
            End If
            If ParseTag(Tag) = bdEditEncounter Then
                PositionCreature ObjectListX, TreeViewX, Tag, ObjectEdit
            End If
        Case bdEditItem
            Set ObjectEdit = ObjectX.AddItem
            Index = ObjectEdit.Index
            ObjectEdit.ReadFromFile c
            ObjectEdit.Index = Index
            ShowItem ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListItems
            End If
            If ParseTag(Tag) = bdEditEncounter Then
                PositionItem ObjectListX, TreeViewX, Tag, ObjectEdit
            End If
        Case bdEditTrigger
            Set ObjectEdit = ObjectX.AddTrigger
            Index = ObjectEdit.Index
            ObjectEdit.ReadFromFile c
            ObjectEdit.Index = Index
            ShowTrigger ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListTriggers
            End If
        Case bdEditConvo
            Set ObjectEdit = ObjectX.AddConversation
            Index = ObjectEdit.Index
            ObjectEdit.ReadFromFile c
            ObjectEdit.Index = Index
            ShowConversation ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListConvos
            End If
        Case bdEditTheme
            Set ObjectEdit = ObjectX.AddTheme
            Index = ObjectEdit.Index
            ObjectEdit.ReadFromFile c
            ObjectEdit.Index = Index
            ShowTheme ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListThemes
            End If
        Case bdEditArea
            Set ObjectEdit = ObjectX.AddArea
            ObjectEdit.FileName = FileName
            Index = ObjectEdit.Index
            ShowArea ObjectListX, TreeViewX, Tag, ObjectEdit
            Set ObjectEdit.Plot = New Plot
            ObjectEdit.Plot.ReadFromFile c
            ObjectEdit.IsLoaded = True
            OpenArea ObjectEdit
            If Found = True Then
                FormX.ListAreas
            End If
    End Select
    ' Close file
    Close #c
    Screen.MousePointer = 0
    Exit Sub
ErrorHandler:
    Resume Next
End Sub

Public Function FindNext(Text As String, ObjectType As Integer, Direction As Integer, WholeWord As Integer, MatchCase As Integer, PatternMatch As Integer, Silent As Integer) As Integer
    Dim c As Integer, NodeX As Node, Found As Integer
    ' Configure Matching Text
    If WholeWord = True Then
        Text = " " & Text & " "
    End If
    If PatternMatch = True Then
        Text = "*" & Text & "*"
    End If
    ' Move off the current Node based on direction searching
    Found = False
    Select Case Direction
        Case 0  ' All
            LastNode = LoopNumber(1, TreeViewX.Nodes.Count, LastNode, 1)
            Found = (LastNode = TreeViewX.Nodes.Count)
        Case 1  ' Down
            LastNode = LastNode + 1
            Found = (LastNode > TreeViewX.Nodes.Count)
        Case 2  ' Up
            LastNode = LastNode - 1
            Found = (LastNode < 1)
    End Select
    If Found = True Then
        If Not Silent Then
            MsgBox "The specified region has been searched.", vbOKOnly Or vbExclamation, "Find"
            HoldNode = LastNode
        End If
        FindNext = False
        Exit Function
    End If
    ' Search
    Found = False
    Screen.MousePointer = 11
    LastNode = Greatest(Least(TreeViewX.Nodes.Count, LastNode), 1)
    Do
        frmSearch.Caption = "Searching " & LastNode & " of " & TreeViewX.Nodes.Count
        frmSearch.Refresh
        Set NodeX = TreeViewX.Nodes(LastNode)
        ' If valid then see if name matches
        If ParseTag(NodeX.Tag) = ObjectType Then
            If NodeX.Text Like Text Or (MatchCase = False And UCase(NodeX.Text) Like UCase(Text)) Then
                Found = True
                Exit Do
            End If
        End If
        ' Next Object
        Select Case Direction
            Case 0  ' All
                LastNode = LoopNumber(1, TreeViewX.Nodes.Count, LastNode, 1)
                If LastNode = TreeViewX.Nodes.Count Then
                    Exit Do
                End If
            Case 1  ' Down
                LastNode = LastNode + 1
                If LastNode > TreeViewX.Nodes.Count Then
                    Exit Do
                End If
            Case 2  ' Up
                LastNode = LastNode - 1
                If LastNode < 1 Then
                    Exit Do
                End If
        End Select
    Loop
    ' If Found then show Properties
    If Found = True Then
        ' Close last found
        If TreeViewX.Tag <> "" And Not Silent Then
            For c = 0 To Forms.Count - 1
                If Forms(c).Tag = TreeViewX.Tag Then
                    Unload Forms(c)
                    Exit For
                End If
            Next c
        End If
        Set TreeViewX.SelectedItem = TreeViewX.Nodes(NodeX.Tag)
        TreeViewX.Tag = NodeX.Tag
        If Not Silent Then
            EditProperties NodeX.Tag, frmSearch.Left, frmSearch.Top + frmSearch.Height
        End If
        FindNext = True
    Else
        If Not Silent Then
            MsgBox "The specified region has been searched. No more matches found.", vbOKOnly Or vbExclamation, "Find"
        End If
        FindNext = False
    End If
    Screen.MousePointer = 0
End Function

Public Sub FindReplace(Index As Integer, Refresh As Integer)
    Dim ObjectX As Object, ParentX As Object, CreatureX As Creature, ItemX As Item
    Dim TriggerX As Trigger, ConversationX As Conversation
    Dim c As Integer, Tag As String
    ' Find open form for Search (if there is an open object and a selected replace)
    If TreeViewX.Tag <> "" And Index > 0 Then
        Dirty = True
        Tag = TreeViewX.Tag
        Set ObjectX = ObjectListX(Tag)
        Select Case ParseTag(Tag)
            Case bdEditEncounter
                ' Remove child objects from the tree
                If Refresh = True Then
                    For Each CreatureX In ObjectX.Creatures
                        EditDelete Tag & "X" & CreatureX.Index
                    Next CreatureX
                    For Each ItemX In ObjectX.Items
                        EditDelete Tag & "I" & ItemX.Index
                    Next ItemX
                    For Each TriggerX In ObjectX.Triggers
                        EditDelete Tag & "T" & TriggerX.Index
                    Next TriggerX
                End If
                ' Copy from Buffer and redisplay
                ObjectX.Copy CopyBufferSet(Index)
                If Refresh = True Then
                    TreeViewX.Nodes(Tag).Text = ObjectX.Name
                    ' Restore child objects to the tree
                    For Each CreatureX In ObjectX.Creatures
                        ShowCreature ObjectListX, TreeViewX, Tag, CreatureX
                    Next CreatureX
                    For Each ItemX In ObjectX.Items
                        ShowItem ObjectListX, TreeViewX, Tag, ItemX
                    Next ItemX
                    For Each TriggerX In ObjectX.Triggers
                        ShowTrigger ObjectListX, TreeViewX, Tag, TriggerX
                    Next TriggerX
                End If
            Case bdEditCreature
                ' Remove child objects from the tree
                If Refresh = True Then
                    For Each ItemX In ObjectX.Items
                        EditDelete Tag & "I" & ItemX.Index
                    Next ItemX
                    For Each TriggerX In ObjectX.Triggers
                        EditDelete Tag & "T" & TriggerX.Index
                    Next TriggerX
                    For Each ConversationX In ObjectX.Conversations
                        EditDelete Tag & "C" & ConversationX.Index
                    Next ConversationX
                End If
                ' Copy from Buffer and redisplay
                ObjectX.Copy CopyBufferSet(Index)
                If Refresh = True Then
                    TreeViewX.Nodes(Tag).Text = ObjectX.Name
                    ' Restore child objects to the tree
                    For Each TriggerX In ObjectX.Triggers
                        ShowTrigger ObjectListX, TreeViewX, Tag, TriggerX
                    Next TriggerX
                    For Each ItemX In ObjectX.Items
                        ShowItem ObjectListX, TreeViewX, Tag, ItemX
                    Next ItemX
                    For Each ConversationX In ObjectX.Conversations
                        ShowConversation ObjectListX, TreeViewX, Tag, ConversationX
                    Next ConversationX
                End If
            Case bdEditItem
                ' Remove child objects from the tree
                If Refresh = True Then
                    For Each ItemX In ObjectX.Items
                        EditDelete Tag & "I" & ItemX.Index
                    Next ItemX
                    For Each TriggerX In ObjectX.Triggers
                        EditDelete Tag & "T" & TriggerX.Index
                    Next TriggerX
                End If
                ' Copy from Buffer and redisplay
                ObjectX.Copy CopyBufferSet(Index)
                If Refresh = True Then
                    TreeViewX.Nodes(Tag).Text = ObjectX.Name
                    ' Restore child objects to the tree
                    For Each TriggerX In ObjectX.Triggers
                        ShowTrigger ObjectListX, TreeViewX, Tag, TriggerX
                    Next TriggerX
                    For Each ItemX In ObjectX.Items
                        ShowItem ObjectListX, TreeViewX, Tag, ItemX
                    Next ItemX
                End If
            Case bdEditTrigger
                ' Remove child objects from the tree
                If Refresh = True Then
                    For Each CreatureX In ObjectX.Creatures
                        EditDelete Tag & "X" & CreatureX.Index
                    Next CreatureX
                    For Each ItemX In ObjectX.Items
                        EditDelete Tag & "I" & ItemX.Index
                    Next ItemX
                    For Each TriggerX In ObjectX.Triggers
                        EditDelete Tag & "T" & TriggerX.Index
                    Next TriggerX
                End If
                ' Copy from Buffer and redisplay
                ObjectX.Copy CopyBufferSet(Index)
                If Refresh = True Then
                    TreeViewX.Nodes(Tag).Text = TriggerName(ObjectX.TriggerType) & " " & ObjectX.Name
                    ' Restore child objects to the tree
                    For Each CreatureX In ObjectX.Creatures
                        ShowCreature ObjectListX, TreeViewX, Tag, CreatureX
                    Next CreatureX
                    For Each ItemX In ObjectX.Items
                        ShowItem ObjectListX, TreeViewX, Tag, ItemX
                    Next ItemX
                    For Each TriggerX In ObjectX.Triggers
                        ShowTrigger ObjectListX, TreeViewX, Tag, TriggerX
                    Next TriggerX
                End If
        End Select
        ' Redisplay in the open form
        For c = 0 To Forms.Count - 1
            If Forms(c).Tag = Tag Then
                Select Case ParseTag(Tag)
                    Case bdEditEncounter
                        If InStr(Tag, "Themes") > 0 Then
                            Set ParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Parent.Tag)
                        Else
                            Set ParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Tag)
                        End If
                        Forms(c).ShowEncounter TreeViewX, ParentX, ObjectX
                    Case bdEditCreature
                        Forms(c).ShowMons TreeViewX, ObjectX
                    Case bdEditItem
                        Forms(c).ShowItem TreeViewX, ObjectX
                    Case bdEditTrigger
                        Select Case ParseTag(TreeViewX.Nodes(Tag).Parent.Tag)
                            Case bdEditEncounter
                                Forms(c).ShowTrigger TreeViewX, ObjectX, bdTrigEncounter
                            Case bdEditItem
                                Forms(c).ShowTrigger TreeViewX, ObjectX, bdTrigItem
                            Case bdEditCreature
                                Forms(c).ShowTrigger TreeViewX, ObjectX, bdTrigCreature
                            Case bdEditTomeTriggers
                                Forms(c).ShowTrigger TreeViewX, ObjectX, bdTrigTome
                            Case bdEditTopic
                                Forms(c).ShowTrigger TreeViewX, ObjectX, bdTrigTopic
                            Case bdEditTrigger
                                Forms(c).ShowTrigger TreeViewX, ObjectX, bdTrigTrig
                            Case bdEditTile
                                Forms(c).ShowTrigger TreeViewX, ObjectX, bdTrigTile
                        End Select
                End Select
                Exit For
            End If
        Next c
    End If
End Sub

Public Sub EditAdd(Tag As String, AddType As Integer)
    Dim ObjectX As Object, ObjectEdit As Object, i As Integer
    Dim c As Integer, FormX As Form, Found As Integer
    Set ObjectX = ObjectListX(Tag)
    ' Show in Open Form (if there is one)
    Select Case ParseTag(Tag)
        Case bdEditMapEncounters
            i = 10
        Case bdEditMapTiles, bdEditTile
            i = 5
        Case bdEditMapTileSets
            i = 8
        Case bdEditMapThemes
            i = 6
        Case bdEditTomeParty
            i = 5
        Case bdEditTomeJournals
            i = 8
        Case bdEditTomeTriggers
            i = 8
        Case bdEditTomeAreas
            i = 5
        Case Else
            i = 0
    End Select
    Found = False
    For c = 0 To Forms.Count - 1
        If Forms(c).Tag = Left(Tag, Len(Tag) - i) Then
            Set FormX = Forms(c)
            Found = True
            Exit For
        End If
    Next c
    ' Add object
    Select Case AddType
        Case bdEditMap
            Set ObjectEdit = Area.Plot.AddMap
            ShowMap ObjectListX, TreeViewX, ObjectEdit
            Tag = "M" & ObjectEdit.Index
        Case bdEditEncounter
            Set ObjectEdit = ObjectX.AddEncounter
            ShowEncounter ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListEncounters
            End If
            Tag = Tag & "E" & ObjectEdit.Index
        Case bdEditCreature
            Set ObjectEdit = ObjectX.AddCreature
            ShowCreature ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListCreatures
            End If
            If ParseTag(Tag) = bdEditEncounter Then
                PositionCreature ObjectListX, TreeViewX, Tag, ObjectEdit
            End If
            Tag = Tag & "X" & ObjectEdit.Index
        Case bdEditItem
            Set ObjectEdit = ObjectX.AddItem
            ShowItem ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListItems
            End If
            If ParseTag(Tag) = bdEditEncounter Then
                PositionItem ObjectListX, TreeViewX, Tag, ObjectEdit
            End If
            Tag = Tag & "I" & ObjectEdit.Index
        Case bdEditTrigger
            Set ObjectEdit = ObjectX.AddTrigger
            ShowTrigger ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListTriggers
            End If
            Tag = Tag & "T" & ObjectEdit.Index
        Case bdEditConvo
            Set ObjectEdit = ObjectX.AddConversation
            ShowConversation ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListConvos
            End If
            Tag = Tag & "C" & ObjectEdit.Index
        Case bdEditTopic
            Set ObjectEdit = ObjectX.AddTopic
            ShowTopic ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListTopics
            End If
            Tag = Tag & "Q" & ObjectEdit.Index
        Case bdEditTheme
            Set ObjectEdit = ObjectX.AddTheme
            ShowTheme ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListThemes
            End If
            Tag = Tag & "R" & ObjectEdit.Index
        Case bdEditTile
            Set ObjectEdit = ObjectX.AddTile
            ShowTile ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListTiles
            End If
            ' Find Map Graphic too (if open)
            Found = False
            For c = 0 To Forms.Count - 1
                If Right(Forms(c).Tag, 7) = "Graphic" Then
                    If Left(Forms(c).Tag, Len(Forms(c).Tag) - 7) = Left(Tag, Len(Tag) - 5) Then
                        Forms(c).SetTileList
                        Exit For
                    End If
                End If
            Next c
            Tag = Tag & "L" & ObjectEdit.Index
        Case bdEditEntryPoint
            Set ObjectEdit = ObjectX.AddEntryPoint
            ShowEntryPoint ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListEntryPoints
            End If
            Tag = Tag & "P" & ObjectEdit.Index
        Case bdEditTileSet
            Set ObjectEdit = ObjectX.AddTileSet
            ShowTileSet ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListTileSets
            End If
            Tag = Tag & "W" & ObjectEdit.Index
        Case bdEditFactoid
            Set ObjectEdit = ObjectX.AddFactoid
            ShowFactoid ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListFactoids
            End If
            Tag = Tag & "F" & ObjectEdit.Index
        Case bdEditJournal
            Set ObjectEdit = ObjectX.AddJournal
            ShowJournal ObjectListX, TreeViewX, Tag, ObjectEdit
            If Found = True Then
                FormX.ListJournals
            End If
            Tag = Tag & "J" & ObjectEdit.Index
        Case bdEditArea
            Set ObjectEdit = ObjectX.AddArea
            Set ObjectEdit.Plot = New Plot
            ObjectEdit.Plot.AddMap
            ShowArea ObjectListX, TreeViewX, Tag, ObjectEdit
            ObjectEdit.Plot.Maps(1).AddEntryPoint
            OpenArea ObjectEdit
            If Found = True Then
                FormX.ListAreas
            End If
            Tag = Tag & "A" & ObjectEdit.Index
            Exit Sub
    End Select
    EditProperties Tag
    Dirty = True
End Sub

Public Sub EditSave(Tag As String, SaveType As Integer)
    Dim ObjectX As Object, ObjectEdit As Object, i As Integer
    Dim c As Integer, FormX As Form, Found As Integer, rc As Long
    Dim FileName As String
    If bdBeta = 1 Then
        rc = MsgBox("You cannot save in the demo version of Creator.", _
            vbExclamation, "RuneSword Creator 2")
        Exit Sub
    End If
    On Error Resume Next
    dlgFile.CancelError = True
    Select Case SaveType
        Case bdEditMap
            dlgFile.DialogTitle = "Save to Map Library"
            dlgFile.Filter = "Map Files (*.rsm)|*.rsm|All Files (*.*)|*.*"
        Case bdEditEncounter
            dlgFile.DialogTitle = "Save to Encounter Library"
            dlgFile.Filter = "Encounter Files (*.rse)|*.rse|All Files (*.*)|*.*"
        Case bdEditCreature
            dlgFile.DialogTitle = "Save to Creature Library"
            dlgFile.Filter = "Creature Files (*.rsc)|*.rsc|All Files (*.*)|*.*"
        Case bdEditItem
            dlgFile.DialogTitle = "Save to Item Library"
            dlgFile.Filter = "Item Files (*.rsi)|*.rsi|All Files (*.*)|*.*"
        Case bdEditTrigger
            dlgFile.DialogTitle = "Save to Trigger Library"
            dlgFile.Filter = "Trigger Files (*.rst)|*.rst|All Files (*.*)|*.*"
        Case bdEditConvo
            dlgFile.DialogTitle = "Save to Conversation Library"
            dlgFile.Filter = "Conversation Files (*.rsq)|*.rsq|All Files (*.*)|*.*"
        Case bdEditTheme
            dlgFile.DialogTitle = "Save to Theme Library"
            dlgFile.Filter = "Theme Files (*.rsr)|*.rsr|All Files (*.*)|*.*"
        Case bdEditArea
            dlgFile.DialogTitle = "Save to Area Library"
            dlgFile.Filter = "Area Files (*.rsa)|*.rsa|All Files (*.*)|*.*"
    End Select
    dlgFile.FilterIndex = 1
    dlgFile.Flags = cdlOFNHideReadOnly Or cdlOFNNoChangeDir Or cdlOFNOverwritePrompt Or cdlOFNHideReadOnly
    Set ObjectX = ObjectListX(Tag)
    dlgFile.FileName = ObjectX.Name
    dlgFile.ShowSave
    If Err.Number = cdlCancel Then
        Exit Sub
    End If
    ' Set cursor to hourglass
    FileName = dlgFile.FileName
    Screen.MousePointer = 11
    c = FreeFile
    Kill FileName
    Open FileName For Binary As c
    ObjectX.SaveToFile c
    Close #c
    Screen.MousePointer = 0
    Exit Sub
ErrorHandler:
    Resume Next
End Sub

Public Sub EditDelete(Tag As String)
    Dim c As Integer, i As Integer, ObjectDelete As Object
    Dim ObjectX As Object, FormX As Form, Found As Integer
    Dim EncounterX As Encounter, FactoidX As Factoid
    Dim CreatureX As Creature, TriggerX As Trigger, ItemX As Item
    Dim ConversationX As Conversation, TopicX As Topic
    Dim ParentTag As String, TileX As Tile, TileSetX As TileSet
    Dim ThemeX As Theme, EntryPointX As EntryPoint, AreaX As Area
    Dim JournalX As Journal
    ' Delete object
    Screen.MousePointer = 11
    If ParseTag(Tag) = bdEditMap Then
        ParentTag = ""
        Set ObjectX = Area
    ElseIf ParseTag(Tag) = bdEditTome Then
        ParentTag = ""
        Set ObjectX = Tome
    Else
        ParentTag = TreeViewX.Nodes(Tag).Parent.Tag
        Set ObjectX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Tag)
    End If
    ' Show in Open Form (if there is one)
    Select Case ParseTag(ParentTag)
        Case bdEditMapEncounters
            i = 10
        Case bdEditMapTiles
            i = 5
        Case bdEditMapTileSets
            i = 8
        Case bdEditMapThemes
            i = 6
        Case bdEditMapEntryPoints
            i = 11
        Case bdEditTomeParty
            i = 5
        Case bdEditTomeJournals
            i = 7
        Case bdEditTomeTriggers
            i = 8
        Case Else
            i = 0
    End Select
    Found = False
    For c = 0 To Forms.Count - 1
        If Forms(c).Tag = Left(ParentTag, Len(ParentTag) - i) Then
            Set FormX = Forms(c)
            Found = True
            Exit For
        End If
    Next c
    ' Set object to delete
    Set ObjectDelete = ObjectListX(Tag)
    ' Delete the object
    Select Case ParseTag(Tag)
        Case bdEditTome
            For Each CreatureX In ObjectDelete.Creatures
                EditDelete Tag & "PartyX" & CreatureX.Index
            Next CreatureX
            For Each FactoidX In ObjectDelete.Factoids
                EditDelete Tag & "FactoidsF" & FactoidX.Index
            Next FactoidX
            For Each JournalX In ObjectDelete.Journals
                EditDelete Tag & "JournalsJ" & JournalX.Index
            Next JournalX
            For Each TriggerX In ObjectDelete.Triggers
                EditDelete Tag & "TriggersT" & TriggerX.Index
            Next TriggerX
            For Each AreaX In ObjectDelete.Areas
                EditDelete Tag & "AreasT" & AreaX.Index
            Next AreaX
            ObjectListX.Remove Tag & "Party"
            ObjectListX.Remove Tag & "Journal"
            ObjectListX.Remove Tag & "Triggers"
        Case bdEditMap
            For Each TileX In ObjectDelete.Tiles
                EditDelete Tag & "TilesL" & TileX.Index
            Next TileX
            For Each TileSetX In ObjectDelete.TileSets
                EditDelete Tag & "TileSetsW" & TileSetX.Index
            Next TileSetX
            For Each EntryPointX In ObjectDelete.EntryPoints
                EditDelete Tag & "EntryPointsP" & EntryPointX.Index
            Next EntryPointX
            For Each ThemeX In ObjectDelete.Themes
                EditDelete Tag & "ThemesR" & ThemeX.Index
            Next ThemeX
            For Each EncounterX In ObjectDelete.Encounters
                EditDelete Tag & "EncountersE" & EncounterX.Index
            Next EncounterX
            Area.Plot.RemoveMap "M" & ObjectDelete.Index
            ' Loop through open forms and close if open
            c = 0
            Do While c < Forms.Count
                If Forms(c).Tag = Tag & "Graphic" Then
                    Unload Forms(c)
                    c = c - 1
                End If
                c = c + 1
            Loop
            ObjectListX.Remove Tag & "Graphic"
            ObjectListX.Remove Tag & "Tiles"
            ObjectListX.Remove Tag & "TileSets"
            ObjectListX.Remove Tag & "EntryPoints"
            ObjectListX.Remove Tag & "Themes"
            ObjectListX.Remove Tag & "Encounters"
        Case bdEditDoor
            For Each TriggerX In ObjectDelete.Triggers
                EditDelete Tag & "T" & TriggerX.Index
            Next TriggerX
            ObjectX.RemoveDoor "D" & ObjectDelete.Index
            If Found = True Then
                FormX.ListDoors
            End If
        Case bdEditEncounter
            For Each CreatureX In ObjectDelete.Creatures
                EditDelete Tag & "X" & CreatureX.Index
            Next CreatureX
            For Each ItemX In ObjectDelete.Items
                EditDelete Tag & "I" & ItemX.Index
            Next ItemX
            For Each TriggerX In ObjectDelete.Triggers
                EditDelete Tag & "T" & TriggerX.Index
            Next TriggerX
            ObjectX.RemoveEncounter "E" & ObjectDelete.Index
            If Found = True Then
                FormX.ListEncounters
            End If
        Case bdEditCreature
            For Each ItemX In ObjectDelete.Items
                EditDelete Tag & "I" & ItemX.Index
            Next ItemX
            For Each TriggerX In ObjectDelete.Triggers
                EditDelete Tag & "T" & TriggerX.Index
            Next TriggerX
            For Each ConversationX In ObjectDelete.Conversations
                EditDelete Tag & "C" & ConversationX.Index
            Next ConversationX
            ObjectX.RemoveCreature "X" & ObjectDelete.Index
            If Found = True Then
                FormX.ListCreatures
            End If
        Case bdEditItem
            For Each ItemX In ObjectDelete.Items
                EditDelete Tag & "I" & ItemX.Index
            Next ItemX
            For Each TriggerX In ObjectDelete.Triggers
                EditDelete Tag & "T" & TriggerX.Index
            Next TriggerX
            ObjectX.RemoveItem "I" & ObjectDelete.Index
            If Found = True Then
                FormX.ListItems
            End If
        Case bdEditTrigger
            For Each ItemX In ObjectDelete.Items
                EditDelete Tag & "I" & ItemX.Index
            Next ItemX
            For Each TriggerX In ObjectDelete.Triggers
                EditDelete Tag & "T" & TriggerX.Index
            Next TriggerX
            For Each CreatureX In ObjectDelete.Creatures
                EditDelete Tag & "X" & CreatureX.Index
            Next CreatureX
            ObjectX.RemoveTrigger "T" & ObjectDelete.Index
            If Found = True Then
                FormX.ListTriggers
            End If
        Case bdEditConvo
            For Each TopicX In ObjectDelete.Topics
                EditDelete Tag & "Q" & TopicX.Index
            Next TopicX
            ObjectX.RemoveConversation "C" & ObjectDelete.Index
            If Found = True Then
                FormX.ListConvos
            End If
        Case bdEditTopic
            For Each TriggerX In ObjectDelete.Triggers
                EditDelete Tag & "T" & TriggerX.Index
            Next TriggerX
            For Each FactoidX In ObjectDelete.Factoids
                EditDelete Tag & "F" & FactoidX.Index
            Next FactoidX
            ObjectX.RemoveTopic "Q" & ObjectDelete.Index
            If Found = True Then
                FormX.ListTopics
            End If
        Case bdEditTheme
            For Each EncounterX In ObjectDelete.Encounters
                EditDelete Tag & "E" & EncounterX.Index
            Next EncounterX
            For Each CreatureX In ObjectDelete.Creatures
                EditDelete Tag & "X" & CreatureX.Index
            Next CreatureX
            For Each ItemX In ObjectDelete.Items
                EditDelete Tag & "I" & ItemX.Index
            Next ItemX
            For Each TriggerX In ObjectDelete.Triggers
                EditDelete Tag & "T" & TriggerX.Index
            Next TriggerX
            For Each FactoidX In ObjectDelete.Factoids
                EditDelete Tag & "F" & FactoidX.Index
            Next FactoidX
            ObjectX.RemoveTheme "R" & ObjectDelete.Index
            If Found = True Then
                FormX.ListThemes
            End If
        Case bdEditEntryPoint
            ObjectX.RemoveEntryPoint "P" & ObjectDelete.Index
            If Found = True Then
                FormX.ListEntryPoints
            End If
        Case bdEditTile
            ObjectX.RemoveTile "L" & ObjectDelete.Index
            If Found = True Then
                FormX.ListTiles
            End If
            ' Find Map Graphic too (if open)
            Found = False
            For c = 0 To Forms.Count - 1
                If Right(Forms(c).Tag, 7) = "Graphic" Then
                    If Left(Forms(c).Tag, Len(Forms(c).Tag) - 7) = Left(ParentTag, Len(ParentTag) - 5) Then
                        Forms(c).SetTileList
                        Exit For
                    End If
                End If
            Next c
        Case bdEditTileSet
            ObjectX.RemoveTileSet "W" & ObjectDelete.Index
            If Found = True Then
                FormX.ListTileSets
            End If
        Case bdEditFactoid
            ObjectX.RemoveFactoid "F" & ObjectDelete.Index
            If Found = True Then
                FormX.ListFactoids
            End If
        Case bdEditArea
            ObjectX.RemoveArea "A" & ObjectDelete.Index
        Case Else
            Screen.MousePointer = 0
            Exit Sub
    End Select
    ' Loop through open forms and close if open
    c = 0
    Do While c < Forms.Count
        If Forms(c).Tag = Tag Then
            Unload Forms(c)
            c = c - 1
        End If
        c = c + 1
    Loop
    ' Remove from the tree list
    TreeViewX.Nodes.Remove Tag
    ObjectListX.Remove Tag
    ' If no Areas left, then add one back
    If Tome.Areas.Count < 1 Then
        Set ObjectX = Tome.AddArea
        ShowArea ObjectListX, TreeViewX, "TomeAreas", ObjectX
        ObjectX.Plot.AddMap
        ObjectX.Plot.Maps(1).AddEntryPoint
        OpenArea ObjectX
    End If
    ' If no maps left in Area, add one back
    If Area.Plot.Maps.Count < 1 Then
        Tome.Areas(1).Plot.AddMap
        Tome.Areas(1).Plot.Maps(1).AddEntryPoint
        OpenArea Tome.Areas(1)
    End If
    Screen.MousePointer = 0
    Dirty = True
End Sub

Public Sub EditProperties(Tag As String, Optional AtX As Variant, Optional AtY As Variant)
    Dim c As Integer, Found As Integer, ParentX As Object
    Dim GrandParentX As Object
    Dim ObjectX As Object, NewForm As Form
    On Error GoTo ErrorHandler
    ' Check to see if a Form is already open for this Object
    Found = False
    For c = 0 To Forms.Count - 1
        If Forms(c).Tag = Tag Then
            Forms(c).ZOrder 0
            Found = True
            Exit For
        End If
    Next c
    Set ObjectX = ObjectListX(Tag)
    If Found = False Then
        ' Pop to correct editor based on type of object
        Select Case ParseTag(Tag)
            Case bdEditMap
                Set NewForm = New frmMapProp
                NewForm.ShowMap TreeViewX, ObjectX
            Case bdEditMapGraphic
                Set NewForm = New frmMap
                NewForm.ShowMap TreeViewX, ObjectX
            Case bdEditEncounter
                Set NewForm = New frmEncProp
                If InStr(Tag, "Themes") > 0 Then
                    Set ParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Parent.Tag)
                Else
                    Set ParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Tag)
                End If
                NewForm.ShowEncounter TreeViewX, ParentX, ObjectX
            Case bdEditTileSet
                Set NewForm = New frmTileSetProp
                NewForm.ShowTileSet TreeViewX, ObjectX
            Case bdEditEntryPoint
                Set NewForm = New frmEntryPoint
                NewForm.ShowEntryPoint Tome, ObjectListX(TreeViewX.Nodes(Tag).Parent.Parent.Tag), ObjectX
            Case bdEditTile
                Set NewForm = New frmTileProp
                Set ParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Tag)
                NewForm.ShowTile TreeViewX, ParentX, ObjectX
            Case bdEditItem
                Set NewForm = New frmItem
                NewForm.ShowItem TreeViewX, ObjectX
            Case bdEditCreature
                Set NewForm = New frmMonsProp
                NewForm.ShowMons TreeViewX, ObjectX
            Case bdEditTrigger
                ' Find any open Trigger Property Sheets and Close them (max open is two)
                Found = 0
                For c = 0 To Forms.Count - 1
                    If ParseTag(Forms(c).Tag) = bdEditTrigger Then
                        Found = Found + 1
                    End If
                Next c
                c = 0
                If Found > 2 Then
                    Do Until c > Forms.Count Or Found < 3
                        If ParseTag(Forms(c).Tag) = bdEditTrigger Then
                            Unload Forms(c)
                            Found = Found - 1
                        Else
                            c = c + 1
                        End If
                    Loop
                End If
                ' Open a new sheet for editing
                Set NewForm = New frmTriggerProp
                Select Case ParseTag(TreeViewX.Nodes(Tag).Parent.Tag)
                    Case bdEditEncounter
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigEncounter
                    Case bdEditItem
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigItem
                    Case bdEditCreature
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigCreature
                    Case bdEditTomeTriggers
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigTome
                    Case bdEditTopic
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigTopic
                    Case bdEditTrigger
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigTrig
                    Case bdEditTile
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigTile
                    Case bdEditEncounter
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigEncounter
                    Case bdEditTheme
                        NewForm.ShowTrigger TreeViewX, ObjectX, bdTrigTheme
                End Select
                NewForm.Left = 0
            Case bdEditConvo
                Set NewForm = New frmConvoProp
                Set ParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Tag)
                NewForm.ShowConvo TreeViewX, ParentX, ObjectX
            Case bdEditTopic
                Set NewForm = New frmTopic
                Set ParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Tag)
                Set GrandParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Parent.Tag)
                NewForm.ShowTopic TreeViewX, GrandParentX, ParentX, ObjectX
            Case bdEditTheme
                Set NewForm = New frmThemeProp
                Set ParentX = ObjectListX(TreeViewX.Nodes(Tag).Parent.Tag)
                NewForm.ShowTheme TreeViewX, ParentX, ObjectX
            Case bdEditTome
                Set NewForm = New frmTome
                NewForm.ShowTome TreeViewX, ObjectX
            Case bdEditArea
                OpenArea ObjectX
                Exit Sub
            Case bdEditFactoid
                Set NewForm = New frmFactoid
                NewForm.ShowFactoid TreeViewX, ObjectX
            Case bdEditJournal
                Set NewForm = New frmJournal
                NewForm.ShowJournal TreeViewX, ObjectX
            Case Else
                Exit Sub
        End Select
        NewForm.Tag = Tag
        If Not IsMissing(AtX) And Not IsMissing(AtY) Then
            NewForm.Left = AtX: NewForm.Top = AtY
        End If
        NewForm.Show
        Set NewForm = Nothing
    End If
    
ErrorHandler:
    Exit Sub
End Sub

Public Sub SetupMenu(ToList As Collection, ToTree As TreeView, Tag As String)
    Dim c As Integer
    Set ObjectListX = ToList
    Set TreeViewX = ToTree
    mnuEditLine1.Visible = True
    mnuEditLine2.Visible = False
    mnuEditLine3.Visible = False
    For c = 0 To 4
        mnuEditNewObj(c).Visible = False
        mnuEditLoadObj(c).Visible = False
    Next c
    mnuEditLine4.Visible = False
    mnuEditSave.Visible = False
    Select Case ParseTag(Tag)
        Case bdEditTome
            mnuEditProperties.Caption = "Tome Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            mnuEditPaste.Visible = False
        Case bdEditTomeParty
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditCreature
                    mnuEditPaste.Caption = "Paste Creature"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Creature"
            mnuEditNewObj(0).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Creature from Library..."
            mnuEditLoadObj(0).Visible = True
        Case bdEditTomeFactoids
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditFactoid
                    mnuEditPaste.Caption = "Paste Factoid"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Factoid"
            mnuEditNewObj(0).Visible = True
        Case bdEditTomeJournals
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditJournal
                    mnuEditPaste.Caption = "Paste Journal Entry"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Journal Entry"
            mnuEditNewObj(0).Visible = True
        Case bdEditTomeTriggers
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditTrigger
                    mnuEditPaste.Caption = "Paste Trigger"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Trigger"
            mnuEditNewObj(0).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Trigger from Library..."
            mnuEditLoadObj(0).Visible = True
        Case bdEditTomeAreas
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditArea
                    mnuEditPaste.Caption = "Paste Area"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Area"
            mnuEditNewObj(0).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Area from Library..."
            mnuEditLoadObj(0).Visible = True
            mnuEditLine4.Visible = False
            mnuEditSave.Visible = False
        Case bdEditArea
            mnuEditProperties.Caption = "Edit Area"
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = False
            Select Case BufferType
                Case bdEditArea
                    mnuEditPaste.Caption = "Paste Area"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = False
            mnuEditNewObj(0).Visible = False
            mnuEditLine3.Visible = False
            mnuEditLoadObj(0).Visible = False
            mnuEditLine4.Visible = True
            mnuEditSave.Caption = "Save Area to Library..."
            mnuEditSave.Visible = True
        Case bdEditMap
            mnuEditProperties.Caption = "Map Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditMap
                    mnuEditPaste.Caption = "Paste Map"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Map"
            mnuEditNewObj(0).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Map from Library..."
            mnuEditLoadObj(0).Visible = True
            mnuEditLine4.Visible = True
            mnuEditSave.Caption = "Save Map to Library..."
            mnuEditSave.Visible = True
        Case bdEditMapTileSets
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditTileSet
                    mnuEditPaste.Caption = "Paste TileSet"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New TileSet"
            mnuEditNewObj(0).Visible = True
        Case bdEditMapTiles
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditTile
                    mnuEditPaste.Caption = "Paste Tile"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Tile"
            mnuEditNewObj(0).Visible = True
        Case bdEditMapEntryPoints
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditEntryPoint
                    mnuEditPaste.Caption = "Paste EntryPoint"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New EntryPoint"
            mnuEditNewObj(0).Visible = True
        Case bdEditTileSet
            mnuEditProperties.Caption = "TileSet Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = False
        Case bdEditTile
            mnuEditProperties.Caption = "Tile Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditTrigger
                    mnuEditPaste.Caption = "Paste Trigger"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
        Case bdEditEntryPoint
            mnuEditProperties.Caption = "EntryPoint Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
        Case bdEditMapThemes
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditTheme
                    mnuEditPaste.Caption = "Paste Theme"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Theme"
            mnuEditNewObj(0).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Theme from Library..."
            mnuEditLoadObj(0).Visible = True
        Case bdEditMapEncounters
            mnuEditPaste.Visible = True
            mnuEditProperties.Visible = False
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditCopy.Visible = False
            Select Case BufferType
                Case bdEditEncounter
                    mnuEditPaste.Caption = "Paste Encounter"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Encounter"
            mnuEditNewObj(0).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Encounter from Library..."
            mnuEditLoadObj(0).Visible = True
        Case bdEditMapGraphic
            mnuEditProperties.Caption = "Edit Graphic"
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = False
            mnuEditCut.Visible = False
            mnuEditPaste.Visible = False
            mnuEditCopy.Visible = False
        Case bdEditEncounter
            mnuEditProperties.Caption = "Encounter Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditTrigger
                    mnuEditPaste.Caption = "Paste Trigger"
                    mnuEditPaste.Enabled = True
                Case bdEditCreature
                    mnuEditPaste.Caption = "Paste Creature"
                    mnuEditPaste.Enabled = True
                Case bdEditItem
                    mnuEditPaste.Caption = "Paste Item"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Creature"
            mnuEditNewObj(0).Visible = True
            mnuEditNewObj(1).Caption = "New Item"
            mnuEditNewObj(1).Visible = True
            mnuEditNewObj(2).Caption = "New Trigger"
            mnuEditNewObj(2).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Creature from Library..."
            mnuEditLoadObj(0).Visible = True
            mnuEditLoadObj(1).Caption = "Insert Item from Library..."
            mnuEditLoadObj(1).Visible = True
            mnuEditLoadObj(2).Caption = "Insert Trigger from Library..."
            mnuEditLoadObj(2).Visible = True
            mnuEditLine4.Visible = True
            mnuEditSave.Caption = "Save Encounter to Library..."
            mnuEditSave.Visible = True
        Case bdEditCreature
            mnuEditProperties.Caption = "Creature Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditTrigger
                    mnuEditPaste.Caption = "Paste Trigger"
                    mnuEditPaste.Enabled = True
                Case bdEditItem
                    mnuEditPaste.Caption = "Paste Item"
                    mnuEditPaste.Enabled = True
                Case bdEditConvo
                    mnuEditPaste.Caption = "Paste Conversation"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Item"
            mnuEditNewObj(0).Visible = True
            mnuEditNewObj(1).Caption = "New Trigger"
            mnuEditNewObj(1).Visible = True
            mnuEditNewObj(2).Caption = "New Conversation"
            mnuEditNewObj(2).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Item from Library..."
            mnuEditLoadObj(0).Visible = True
            mnuEditLoadObj(1).Caption = "Insert Trigger from Library..."
            mnuEditLoadObj(1).Visible = True
            mnuEditLoadObj(2).Caption = "Insert Conversation from Library..."
            mnuEditLoadObj(2).Visible = True
            mnuEditLine4.Visible = True
            mnuEditSave.Caption = "Save Creature to Library..."
            mnuEditSave.Visible = True
        Case bdEditItem
            mnuEditProperties.Caption = "Item Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditTrigger
                    mnuEditPaste.Caption = "Paste Trigger"
                    mnuEditPaste.Enabled = True
                Case bdEditItem
                    mnuEditPaste.Caption = "Paste Item"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Item"
            mnuEditNewObj(0).Visible = True
            mnuEditNewObj(1).Caption = "New Trigger"
            mnuEditNewObj(1).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Item from Library..."
            mnuEditLoadObj(0).Visible = True
            mnuEditLoadObj(1).Caption = "Insert Trigger from Library..."
            mnuEditLoadObj(1).Visible = True
            mnuEditLine4.Visible = True
            mnuEditSave.Caption = "Save Item to Library..."
            mnuEditSave.Visible = True
        Case bdEditTrigger
            mnuEditProperties.Caption = "Trigger Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditItem
                    mnuEditPaste.Caption = "Paste Item"
                    mnuEditPaste.Enabled = True
                Case bdEditCreature
                    mnuEditPaste.Caption = "Paste Creature"
                    mnuEditPaste.Enabled = True
                Case bdEditTrigger
                    mnuEditPaste.Caption = "Paste Trigger"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Item"
            mnuEditNewObj(0).Visible = True
            mnuEditNewObj(1).Caption = "New Creature"
            mnuEditNewObj(1).Visible = True
            mnuEditNewObj(2).Caption = "New Trigger"
            mnuEditNewObj(2).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Item from Library..."
            mnuEditLoadObj(0).Visible = True
            mnuEditLoadObj(1).Caption = "Insert Creature from Library..."
            mnuEditLoadObj(1).Visible = True
            mnuEditLoadObj(2).Caption = "Insert Trigger from Library..."
            mnuEditLoadObj(2).Visible = True
            mnuEditLine4.Visible = True
            mnuEditSave.Caption = "Save Trigger to Library..."
            mnuEditSave.Visible = True
        Case bdEditTheme
            mnuEditProperties.Caption = "Theme Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditFactoid
                    mnuEditPaste.Caption = "Paste Description"
                    mnuEditPaste.Enabled = True
                Case bdEditTrigger
                    mnuEditPaste.Caption = "Paste Trigger"
                    mnuEditPaste.Enabled = True
                Case bdEditCreature
                    mnuEditPaste.Caption = "Paste Creature"
                    mnuEditPaste.Enabled = True
                Case bdEditItem
                    mnuEditPaste.Caption = "Paste Item"
                    mnuEditPaste.Enabled = True
                Case bdEditEncounter
                    mnuEditPaste.Caption = "Paste Encounter"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Creature"
            mnuEditNewObj(0).Visible = True
            mnuEditNewObj(1).Caption = "New Item"
            mnuEditNewObj(1).Visible = True
            mnuEditNewObj(2).Caption = "New Trigger"
            mnuEditNewObj(2).Visible = True
            mnuEditNewObj(3).Caption = "New Encounter"
            mnuEditNewObj(3).Visible = True
            mnuEditNewObj(4).Caption = "New Description"
            mnuEditNewObj(4).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Creature from Library..."
            mnuEditLoadObj(0).Visible = True
            mnuEditLoadObj(1).Caption = "Insert Item from Library..."
            mnuEditLoadObj(1).Visible = True
            mnuEditLoadObj(2).Caption = "Insert Trigger from Library..."
            mnuEditLoadObj(2).Visible = True
            mnuEditLoadObj(3).Caption = "Insert Encounter from Library..."
            mnuEditLoadObj(3).Visible = True
            mnuEditLine4.Visible = True
            mnuEditSave.Caption = "Save Theme to Library..."
            mnuEditSave.Visible = True
        Case bdEditConvo
            mnuEditProperties.Caption = "Conversation Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditTopic
                    mnuEditPaste.Caption = "Paste Topic"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Topic"
            mnuEditNewObj(0).Visible = True
            mnuEditLine4.Visible = True
            mnuEditSave.Caption = "Save Conversation to Library..."
            mnuEditSave.Visible = True
        Case bdEditTopic
            mnuEditProperties.Caption = "Topic Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case bdEditTrigger
                    mnuEditPaste.Caption = "Paste Trigger"
                    mnuEditPaste.Enabled = True
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = True
            mnuEditNewObj(0).Caption = "New Trigger"
            mnuEditNewObj(0).Visible = True
            mnuEditLine3.Visible = True
            mnuEditLoadObj(0).Caption = "Insert Trigger from Library..."
            mnuEditLoadObj(0).Visible = True
            mnuEditSave.Visible = False
        Case bdEditFactoid
            mnuEditProperties.Caption = "Factoid Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = False
            mnuEditLine3.Visible = False
            mnuEditSave.Visible = False
        Case bdEditJournal
            mnuEditProperties.Caption = "Journal Entry Properties..."
            mnuEditProperties.Visible = True
            mnuEditLine1.Visible = True
            mnuEditCut.Visible = True
            mnuEditCopy.Visible = True
            mnuEditPaste.Visible = True
            Select Case BufferType
                Case Else
                    mnuEditPaste.Caption = "Paste"
                    mnuEditPaste.Enabled = False
            End Select
            mnuEditLine2.Visible = False
            mnuEditLine3.Visible = False
            mnuEditSave.Visible = False
    End Select
    ' Setup Button Toolbar
    tlbMenu.Buttons("Cut").Enabled = (mnuEditCut.Enabled And mnuEditCut.Visible)
    tlbMenu.Buttons("Copy").Enabled = (mnuEditCopy.Enabled And mnuEditCopy.Visible)
    tlbMenu.Buttons("Paste").Enabled = (mnuEditPaste.Enabled And mnuEditPaste.Visible)
End Sub

Private Sub ResizeForm()
    frmProject.Top = 0
    frmProject.Width = frmMDI.ScaleWidth * 0.25
    frmProject.Left = frmMDI.ScaleWidth - frmProject.Width
    frmProject.Height = frmMDI.ScaleHeight
    ' Resize Project
    frmProject.ResizeForm
    frmProject.Show
End Sub

Private Sub EndGame(Fail As Integer)
    Dim rc As Integer
    If Dirty = True Then
        rc = MsgBox("Do you want to save the changes you made to " & Tome.Name & "?", _
            vbYesNoCancel Or vbExclamation, "RuneSword Creator 2")
        If rc = vbYes Then
            If Tome.FileName = "default.tom" Then
                SaveTomeAs
            Else
                SaveTome Tome.LoadPath & "\" & Tome.FileName
            End If
        ElseIf rc = vbCancel Then
            Fail = True
            Exit Sub
        Else
            Dirty = False
        End If
    End If
    Screen.MousePointer = 11
    ShowMsg "Clearing Tome."
    Set TreeViewX = Nothing
    Set ObjectListX = Nothing
    Set Tome = Nothing
    Set Area = Nothing
    ShowMsg "Clearing Tome.."
    Set frmProject.AreaList = Nothing
    ShowMsg "Clearing Tome..."
    Set frmProject.TomeList = Nothing
    ShowMsg "Clearing Tome...."
    Screen.MousePointer = 0
    Fail = False
End Sub

Public Sub OpenArea(AreaX As Area)
    Dim c As Integer, MapX As Map, FileName As String
    On Error Resume Next
    Screen.MousePointer = 11
    ' Load Area
    If AreaX.IsLoaded = False And AreaX.FileName <> "Not Saved" Then
        c = FreeFile
        FileName = Tome.LoadPath & "\" & AreaX.FileName
        Open FileName For Binary As c
        Set AreaX.Plot = New Plot
        AreaX.Plot.ReadFromFile c
        Close #c
    End If
    AreaX.IsLoaded = True
    Set Area = AreaX
    ' Show Area
    frmProject.lblProjectArea.Caption = "Area: " & AreaX.Name
    ' Clear old Project (Area) file
    frmProject.tvwProject.Nodes.Clear
    Set frmProject.AreaList = Nothing
    Set ObjectListX = frmProject.AreaList
    Set TreeViewX = frmProject.tvwProject
    ' Show Maps
    For Each MapX In AreaX.Plot.Maps
        ShowMap ObjectListX, TreeViewX, MapX
    Next MapX
    Set TreeViewX.SelectedItem = TreeViewX.Nodes(1)
    Screen.MousePointer = 0
End Sub

Public Sub OpenTome()
    Dim c As Integer, rc As Integer
    On Error Resume Next
    If Dirty = True Then
        rc = MsgBox("Do you want to save the changes you made to " & Tome.Name & "?", _
            vbYesNoCancel Or vbExclamation, "RuneSword Creator 2")
        If rc = vbYes Then
            If Tome.FileName = "default.tom" Then
                SaveTomeAs
            Else
                SaveTome Tome.LoadPath & "\" & Tome.FileName
            End If
        ElseIf rc = vbCancel Then
            Exit Sub
        Else
            Dirty = False
        End If
    End If
    ' Close all open Forms (that are not critical to the application)
    Do Until c > Forms.Count - 1
        Select Case Forms(c).Name
            Case "frmMDI", "frmUberWizard", "frmProject", "frmAbout"
            Case Else
                Unload Forms(c)
                c = c - 1
        End Select
        c = c + 1
    Loop
    dlgFile.FileName = App.Path & "\Tomes\*.tom"
    dlgFile.CancelError = True
    dlgFile.DialogTitle = "Open Tome"
    dlgFile.Filter = "Tome (*.tom)|*.tom|All Files (*.*)|*.*"
    dlgFile.FilterIndex = 1
    dlgFile.Flags = cdlOFNFileMustExist Or cdlOFNHideReadOnly Or cdlOFNNoChangeDir
    dlgFile.ShowOpen
    If Err.Number = cdlCancel Then
        Exit Sub
    End If
    ' Set cursor to hourglass
    ShowMsg "Loading Tome " & dlgFile.FileTitle & "...."
    Screen.MousePointer = 11
    ' Depending on file chosen, get other files
    c = FreeFile
    Set Tome = New Tome
    Tome.FileName = dlgFile.FileTitle
    Tome.LoadPath = ClipPath(dlgFile.FileName)
    Tome.FullPath = Tome.LoadPath
    Open Tome.LoadPath & "\" & Tome.FileName For Binary As c
    Tome.ReadFromFile c
    Close #c
    ' Show Tome
    ShowTome Tome
    ShowMsg ""
    Screen.MousePointer = 0
End Sub

Private Sub SaveArea(AreaX As Area)
    Dim c As Integer, FileName As String
    On Error GoTo ErrorHandler
    c = FreeFile
    AreaX.FileName = Left(Tome.FileName, InStr(Tome.FileName, ".") - 1) & AreaX.Index & ".rsa"
    FileName = Tome.LoadPath & "\" & AreaX.FileName
    Kill FileName
    Open FileName For Binary As c
    AreaX.Plot.SaveToFile c
    Close #c
    Exit Sub
ErrorHandler:
    Resume Next
End Sub

Private Sub RunTome()
    Dim rc As Long
    ' Check if saved old Tome
    If Dirty = True Then
        rc = MsgBox("Do you want to save the changes you made to " & Tome.Name & "?", _
            vbYesNoCancel Or vbExclamation, "RuneSword Creator 2")
        If rc = vbYes Then
            If Tome.FileName = "default.tom" Then
                SaveTomeAs
            Else
                SaveTome Tome.LoadPath & "\" & Tome.FileName
            End If
        ElseIf rc = vbCancel Then
            Exit Sub
        Else
            Dirty = False
        End If
    End If
    Shell App.Path & "\RuneSword2.exe", 1
End Sub

Private Sub SaveTome(FileName As String)
    Dim c As Integer, AreaX As Area, MapX As Map, Found As Integer
    Dim rc As Long
    Dim MapCnt As Integer, EncCnt As Integer
    If bdBeta = 1 Then
        rc = MsgBox("You cannot save in the demo version of Creator.", _
            vbExclamation, "RuneSword Creator 2")
        Exit Sub
    End If
    ' Proceed with Save
    Screen.MousePointer = 11
    On Error GoTo ErrorHandler
    ' Save open Area file
    For Each AreaX In Tome.Areas
        If AreaX.IsLoaded = True Then
            SaveArea AreaX
        End If
    Next AreaX
    ' Save the Tome
    Kill FileName
    c = FreeFile
    Open FileName For Binary As c
    Tome.FullPath = ClipPath(FileName)
    Tome.SaveToFile c
    Close #c
    Screen.MousePointer = 0
    Dirty = False
    Exit Sub
ErrorHandler:
    Resume Next
End Sub

Private Sub NewTome()
    Dim c As Integer, FileName As String, rc As Long
    ' Check if saved old Tome
    If Dirty = True Then
        rc = MsgBox("Do you want to save the changes you made to " & Tome.Name & "?", _
            vbYesNoCancel Or vbExclamation, "RuneSword Creator 2")
        If rc = vbYes Then
            If Tome.FileName = "default.tom" Then
                SaveTomeAs
            Else
                SaveTome Tome.LoadPath & "\" & Tome.FileName
            End If
        ElseIf rc = vbCancel Then
            Exit Sub
        Else
            Dirty = False
        End If
    End If
    ' Set up default tome and Area
    Set Tome = New Tome
    FileName = Dir(App.Path & "\data\stock\default.tom")
    If FileName = "" Then
        Tome.AreaIndex = 1
        Tome.MapIndex = 1
        Tome.EntryIndex = 1
        Tome.AddArea
        Tome.Areas(1).Plot.AddMap
        Tome.Areas(1).Plot.Maps(1).AddEntryPoint
        Tome.Areas(1).Plot.Maps(1).AddEncounter
    Else
        Screen.MousePointer = 11
        c = FreeFile
        Open App.Path & "\data\stock\default.tom" For Binary As c
        Tome.ReadFromFile c
        Tome.FullPath = App.Path & "\data\stock"
        Tome.LoadPath = App.Path & "\data\stock"
        Tome.FileName = "default.tom"
        Close #c
    End If
    ShowTome Tome
    Screen.MousePointer = 0
    frmUberWizard.InitGame
    frmUberWizard.Left = Greatest((frmMDI.Width - frmProject.Width - frmUberWizard.Width) / 2, 0)
    frmUberWizard.Top = Greatest((frmMDI.Height - frmUberWizard.Height) / 3, 0)
    frmUberWizard.Show 1
End Sub

Public Sub ShowTome(TomeX As Tome)
    Dim NodeX As Node, AreaX As Area, JournalX As Journal
    Dim CreatureX As Creature, FactoidX As Factoid, TriggerX As Trigger
    ' Clear old Tome file
    frmProject.tvwTome.Nodes.Clear
    Set frmProject.TomeList = Nothing
    Set ObjectListX = frmProject.TomeList
    Set TreeViewX = frmProject.tvwTome
    ' List Tome in TreeView
    frmProject.lblProjectTome.Caption = "Tome: " & Tome.Name
    ' Show Tome
    Set NodeX = TreeViewX.Nodes.Add(, , "Tome", TomeX.Name)
    NodeX.Image = "Book"
    NodeX.ExpandedImage = "Book"
    NodeX.Tag = "Tome"
    NodeX.Selected = True
    ObjectListX.Add Item:=TomeX, Key:=NodeX.Tag
    ' Add Party Folder
    Set NodeX = TreeViewX.Nodes.Add("Tome", tvwChild, "TomeParty", "Party")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "TomeParty"
    ObjectListX.Add Item:=TomeX, Key:=NodeX.Tag
    For Each CreatureX In Tome.Creatures
        ShowCreature ObjectListX, TreeViewX, "TomeParty", CreatureX
    Next CreatureX
    ' Add Journal Folder
    Set NodeX = TreeViewX.Nodes.Add("Tome", tvwChild, "TomeJournals", "Journal")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "TomeJournals"
    ObjectListX.Add Item:=TomeX, Key:=NodeX.Tag
    For Each JournalX In Tome.Journals
        ShowJournal ObjectListX, TreeViewX, "TomeJournals", JournalX
    Next JournalX
    ' Add Factoid Folder
    Set NodeX = TreeViewX.Nodes.Add("Tome", tvwChild, "TomeFactoids", "Factoids")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "TomeFactoids"
    ObjectListX.Add Item:=TomeX, Key:=NodeX.Tag
    For Each FactoidX In Tome.Factoids
        ShowFactoid ObjectListX, TreeViewX, "TomeFactoids", FactoidX
    Next FactoidX
    ' Add Trigger Folder
    Set NodeX = TreeViewX.Nodes.Add("Tome", tvwChild, "TomeTriggers", "Triggers")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "TomeTriggers"
    ObjectListX.Add Item:=TomeX, Key:=NodeX.Tag
    For Each TriggerX In Tome.Triggers
        ShowTrigger ObjectListX, TreeViewX, "TomeTriggers", TriggerX
    Next TriggerX
    ' Add Area Folder
    Set NodeX = TreeViewX.Nodes.Add("Tome", tvwChild, "TomeAreas", "Areas")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "TomeAreas"
    ObjectListX.Add Item:=TomeX, Key:=NodeX.Tag
    For Each AreaX In Tome.Areas
        ShowArea ObjectListX, TreeViewX, "TomeAreas", AreaX
    Next AreaX
    If Tome.Areas.Count > 0 Then
        OpenArea Tome.Areas(1)
    End If
End Sub

Private Sub ShowMap(ToList As Collection, ToTree As TreeView, MapX As Map)
    Dim NodeX As Node
    Dim EncounterX As Encounter, ThemeX As Theme
    Dim TileSetX As TileSet, TileX As Tile, EntryPointX As EntryPoint
    ' Add Map Folder
    Set NodeX = ToTree.Nodes.Add(, , "M" & MapX.Index, MapX.Name)
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "M" & MapX.Index
    ToList.Add Item:=MapX, Key:=NodeX.Tag
    ' Add Map Graphic
    Set NodeX = ToTree.Nodes.Add("M" & MapX.Index, tvwChild, "M" & MapX.Index & "Graphic", "Graphic")
    NodeX.Image = "Globe"
    NodeX.Tag = "M" & MapX.Index & "Graphic"
    ToList.Add Item:=MapX, Key:=NodeX.Tag
    ' Add Combat Wallpaper Folder
    Set NodeX = ToTree.Nodes.Add("M" & MapX.Index, tvwChild, "M" & MapX.Index & "TileSets", "Combat Wallpaper")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "M" & MapX.Index & "TileSets"
    ToList.Add Item:=MapX, Key:=NodeX.Tag
    For Each TileSetX In MapX.TileSets
        ShowTileSet ToList, ToTree, "M" & MapX.Index & "TileSets", TileSetX
    Next TileSetX
    ' Add Tiles Folder
    Set NodeX = ToTree.Nodes.Add("M" & MapX.Index, tvwChild, "M" & MapX.Index & "Tiles", "Tiles")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "M" & MapX.Index & "Tiles"
    ToList.Add Item:=MapX, Key:=NodeX.Tag
    For Each TileX In MapX.Tiles
        ShowTile ToList, ToTree, "M" & MapX.Index & "Tiles", TileX
    Next TileX
    ' Add EntryPoints Folder
    Set NodeX = ToTree.Nodes.Add("M" & MapX.Index, tvwChild, "M" & MapX.Index & "EntryPoints", "EntryPoints")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "M" & MapX.Index & "EntryPoints"
    ToList.Add Item:=MapX, Key:=NodeX.Tag
    For Each EntryPointX In MapX.EntryPoints
        ShowEntryPoint ToList, ToTree, "M" & MapX.Index & "EntryPoints", EntryPointX
    Next EntryPointX
    ' Add Themes Folder
    Set NodeX = ToTree.Nodes.Add("M" & MapX.Index, tvwChild, "M" & MapX.Index & "Themes", "Themes")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "M" & MapX.Index & "Themes"
    ToList.Add Item:=MapX, Key:=NodeX.Tag
    For Each ThemeX In MapX.Themes
        ShowTheme ToList, ToTree, "M" & MapX.Index & "Themes", ThemeX
    Next ThemeX
    ' Add Encounters Folder
    Set NodeX = ToTree.Nodes.Add("M" & MapX.Index, tvwChild, "M" & MapX.Index & "Encounters", "Encounters")
    NodeX.Image = "ClosedFile"
    NodeX.ExpandedImage = "OpenFile"
    NodeX.Tag = "M" & MapX.Index & "Encounters"
    ToList.Add Item:=MapX, Key:=NodeX.Tag
    For Each EncounterX In MapX.Encounters
        ShowEncounter ToList, ToTree, "M" & MapX.Index & "Encounters", EncounterX
    Next EncounterX
End Sub

Private Sub ShowTileSet(ToList As Collection, ToTree As TreeView, ParentKey As String, TileSetX As TileSet)
    Dim NodeX As Node
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "W" & TileSetX.Index, TileSetX.Name)
    NodeX.Image = "Text"
    NodeX.Tag = ParentKey & "W" & TileSetX.Index
    ToList.Add Item:=TileSetX, Key:=NodeX.Tag
End Sub

Private Sub ShowEntryPoint(ToList As Collection, ToTree As TreeView, ParentKey As String, EntryPointX As EntryPoint)
    Dim NodeX As Node
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "P" & EntryPointX.Index, EntryPointX.Name & " (" & EntryPointX.MapX & "," & EntryPointX.MapY & ")")
    NodeX.Image = "Globe"
    NodeX.Tag = ParentKey & "P" & EntryPointX.Index
    ToList.Add Item:=EntryPointX, Key:=NodeX.Tag
End Sub

Private Sub ShowTile(ToList As Collection, ToTree As TreeView, ParentKey As String, TileX As Tile)
    Dim NodeX As Node, TriggerX As Trigger
    Set NodeX = frmProject.tvwProject.Nodes.Add(ParentKey, tvwChild, ParentKey & "L" & TileX.Index, TileX.Name)
    NodeX.Image = "Globe"
    NodeX.Tag = ParentKey & "L" & TileX.Index
    ToList.Add Item:=TileX, Key:=NodeX.Tag
End Sub

Public Sub ShowEncounter(ToList As Collection, ToTree As TreeView, ParentKey As String, EncounterX As Encounter)
    Dim NodeX As Node
    Dim TriggerX As Trigger, CreatureX As Creature, ItemX As Item
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "E" & EncounterX.Index, EncounterX.Name)
    NodeX.Image = "Book"
    NodeX.Tag = ParentKey & "E" & EncounterX.Index
    ToList.Add Item:=EncounterX, Key:=NodeX.Tag
    ' Add Triggers
    For Each TriggerX In EncounterX.Triggers
        ShowTrigger ToList, ToTree, ParentKey & "E" & EncounterX.Index, TriggerX
    Next TriggerX
    ' Add Creatures
    For Each CreatureX In EncounterX.Creatures
        ShowCreature ToList, ToTree, ParentKey & "E" & EncounterX.Index, CreatureX
    Next CreatureX
    ' Add Items
    For Each ItemX In EncounterX.Items
        ShowItem ToList, ToTree, ParentKey & "E" & EncounterX.Index, ItemX
    Next ItemX
End Sub

Private Sub ShowTheme(ToList As Collection, ToTree As TreeView, ParentKey As String, ThemeX As Theme)
    Dim NodeX As Node
    Dim EncounterX As Encounter, TriggerX As Trigger
    Dim CreatureX As Creature, ItemX As Item, FactoidX As Factoid
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "R" & ThemeX.Index, ThemeX.Name)
    NodeX.Image = "Book"
    NodeX.Tag = ParentKey & "R" & ThemeX.Index
    ToList.Add Item:=ThemeX, Key:=NodeX.Tag
    ' Add Encounters
    For Each EncounterX In ThemeX.Encounters
        ShowEncounter ToList, ToTree, ParentKey & "R" & ThemeX.Index, EncounterX
    Next EncounterX
    ' Add Triggers
    For Each TriggerX In ThemeX.Triggers
        ShowTrigger ToList, ToTree, ParentKey & "R" & ThemeX.Index, TriggerX
    Next TriggerX
    ' Add Creatures
    For Each CreatureX In ThemeX.Creatures
        ShowCreature ToList, ToTree, ParentKey & "R" & ThemeX.Index, CreatureX
    Next CreatureX
    ' Add Items
    For Each ItemX In ThemeX.Items
        ShowItem ToList, ToTree, ParentKey & "R" & ThemeX.Index, ItemX
    Next ItemX
    ' Add Factoids
    For Each FactoidX In ThemeX.Factoids
        ShowFactoid ToList, ToTree, ParentKey & "R" & ThemeX.Index, FactoidX
    Next FactoidX
End Sub

Public Sub ShowItem(ToList As Collection, ToTree As TreeView, ParentKey As String, ItemX As Item)
    Dim NodeX As Node
    Dim ItemZ As Item, TriggerX As Trigger
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "I" & ItemX.Index, ItemX.Name)
    NodeX.Image = "Text"
    NodeX.Tag = ParentKey & "I" & ItemX.Index
    ToList.Add Item:=ItemX, Key:=NodeX.Tag
    ' Show Items
    For Each ItemZ In ItemX.Items
        ShowItem ToList, ToTree, ParentKey & "I" & ItemX.Index, ItemZ
    Next ItemZ
    ' Show Triggers
    For Each TriggerX In ItemX.Triggers
        ShowTrigger ToList, ToTree, ParentKey & "I" & ItemX.Index, TriggerX
    Next TriggerX
End Sub

Public Sub ShowCreature(ToList As Collection, ToTree As TreeView, ParentKey As String, CreatureX As Creature)
    Dim NodeX As Node
    Dim TriggerX As Trigger, ItemX As Item, ConversationX As Conversation
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "X" & CreatureX.Index, CreatureX.Name)
    NodeX.Image = "Text"
    NodeX.Tag = ParentKey & "X" & CreatureX.Index
    ToList.Add Item:=CreatureX, Key:=NodeX.Tag
    ' Add Creature Triggers
    For Each TriggerX In CreatureX.Triggers
        ShowTrigger ToList, ToTree, ParentKey & "X" & CreatureX.Index, TriggerX
    Next TriggerX
    ' Add Creature Items
    For Each ItemX In CreatureX.Items
        ShowItem ToList, ToTree, ParentKey & "X" & CreatureX.Index, ItemX
    Next ItemX
    ' Add Conversations
    For Each ConversationX In CreatureX.Conversations
        ShowConversation ToList, ToTree, ParentKey & "X" & CreatureX.Index, ConversationX
    Next ConversationX
End Sub

Private Sub ShowConversation(ToList As Collection, ToTree As TreeView, ParentKey As String, ConversationX As Conversation)
    Dim NodeX As Node
    Dim TopicX As Topic
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "C" & ConversationX.Index, ConversationX.Name)
    NodeX.Image = "Doc"
    NodeX.Tag = ParentKey & "C" & ConversationX.Index
    ToList.Add Item:=ConversationX, Key:=NodeX.Tag
    ' Show Topics
    For Each TopicX In ConversationX.Topics
        ShowTopic ToList, ToTree, ParentKey & "C" & ConversationX.Index, TopicX
    Next TopicX
End Sub

Private Sub ShowTopic(ToList As Collection, ToTree As TreeView, ParentKey As String, TopicX As Topic)
    Dim NodeX As Node
    Dim TriggerX As Trigger, FactoidX As Factoid
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "Q" & TopicX.Index, TopicX.Say)
    NodeX.Image = "Doc"
    NodeX.Tag = ParentKey & "Q" & TopicX.Index
    ToList.Add Item:=TopicX, Key:=NodeX.Tag
    ' Show Triggers
    For Each TriggerX In TopicX.Triggers
        ShowTrigger ToList, ToTree, ParentKey & "Q" & TopicX.Index, TriggerX
    Next TriggerX
    ' Show Factoids
    For Each FactoidX In TopicX.Factoids
        ShowFactoid ToList, ToTree, ParentKey & "Q" & TopicX.Index, FactoidX
    Next FactoidX
End Sub

Private Sub ShowFactoid(ToList As Collection, ToTree As TreeView, ParentKey As String, FactoidX As Factoid)
    Dim NodeX As Node
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "F" & FactoidX.Index, FactoidX.Text)
    NodeX.Image = "Doc"
    NodeX.Tag = ParentKey & "F" & FactoidX.Index
    ToList.Add Item:=FactoidX, Key:=NodeX.Tag
End Sub

Private Sub ShowJournal(ToList As Collection, ToTree As TreeView, ParentKey As String, JournalX As Journal)
    Dim NodeX As Node
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "J" & JournalX.Index, JournalX.Text)
    NodeX.Image = "Doc"
    NodeX.Tag = ParentKey & "J" & JournalX.Index
    ToList.Add Item:=JournalX, Key:=NodeX.Tag
End Sub

Public Sub ShowTrigger(ToList As Collection, ToTree As TreeView, ParentKey As String, TriggerX As Trigger)
    Dim NodeX As Node
    Dim CreatureX As Creature, ItemX As Item, TriggerZ As Trigger
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "T" & TriggerX.Index, TriggerName(TriggerX.TriggerType) & " " & TriggerX.Name)
    NodeX.Image = "Exe"
    NodeX.Tag = ParentKey & "T" & TriggerX.Index
    ToList.Add Item:=TriggerX, Key:=NodeX.Tag
    ' Show Creatures
    For Each CreatureX In TriggerX.Creatures
        ShowCreature ToList, ToTree, ParentKey & "T" & TriggerX.Index, CreatureX
    Next CreatureX
    ' Show Items
    For Each ItemX In TriggerX.Items
        ShowItem ToList, ToTree, ParentKey & "T" & TriggerX.Index, ItemX
    Next ItemX
    ' Show Triggers
    For Each TriggerZ In TriggerX.Triggers
        ShowTrigger ToList, ToTree, ParentKey & "T" & TriggerX.Index, TriggerZ
    Next TriggerZ
End Sub

Public Sub ShowArea(ToList As Collection, ToTree As TreeView, ParentKey As String, AreaX As Area)
    Dim NodeX As Node
    Set NodeX = ToTree.Nodes.Add(ParentKey, tvwChild, ParentKey & "A" & AreaX.Index, AreaX.Name)
    NodeX.Image = "Globe"
    NodeX.Tag = ParentKey & "A" & AreaX.Index
    ToList.Add Item:=AreaX, Key:=NodeX.Tag
End Sub

Private Sub InitGame()
    ' Set GlobalWAVState to ON
    GlobalWAVState = 1
    ' Build the Syntax for Triggers
    modDM.BuildSyntax
    ' Load LicNumber
    OptionsLoad False
    ' Set up Default Tome
    Me.Show
    NewTome
End Sub

Private Sub SaveTomeAs()
    Dim rc As Long
    If bdBeta = 1 Then
        rc = MsgBox("You cannot save in the demo version of Creator.", _
            vbExclamation, "RuneSword Creator 2")
        Exit Sub
    End If
    On Error Resume Next
    ChDir App.Path & "\tomes"
    dlgFile.CancelError = True
    dlgFile.Filter = "Tome (*.tom)|*.tom|All Files (*.*)|*.*"
    dlgFile.FilterIndex = 1
    dlgFile.Flags = &H2000&
    dlgFile.ShowSave
    If Err.Number = cdlCancel Then
        Exit Sub
    End If
    ' Set new file names
    Tome.FileName = dlgFile.FileTitle
    Tome.LoadPath = Left(dlgFile.FileName, Len(dlgFile.FileName) - Len(dlgFile.FileTitle) - 1)
    SaveTome Tome.LoadPath & "\" & Tome.FileName
End Sub

Public Sub ShowMsg(Msg As String)
    stbMDI.SimpleText = Msg
    stbMDI.Refresh
End Sub

Private Sub MDIForm_Load()
    InitGame
End Sub

Private Sub MDIForm_QueryUnload(Cancel As Integer, UnloadMode As Integer)
    EndGame Cancel
End Sub

Private Sub MDIForm_Resize()
    ResizeForm
End Sub

Private Sub mnuEditLoadObj_Click(Index As Integer)
    Select Case mnuEditLoadObj(Index).Caption
        Case "Insert Map from Library..."
            EditLoad TreeViewX.SelectedItem.Tag, bdEditMap
        Case "Insert Encounter from Library..."
            EditLoad TreeViewX.SelectedItem.Tag, bdEditEncounter
        Case "Insert Creature from Library..."
            EditLoad TreeViewX.SelectedItem.Tag, bdEditCreature
        Case "Insert Item from Library..."
            EditLoad TreeViewX.SelectedItem.Tag, bdEditItem
        Case "Insert Trigger from Library..."
            EditLoad TreeViewX.SelectedItem.Tag, bdEditTrigger
        Case "Insert Conversation from Library..."
            EditLoad TreeViewX.SelectedItem.Tag, bdEditConvo
        Case "Insert Theme from Library..."
            EditLoad TreeViewX.SelectedItem.Tag, bdEditTheme
        Case "Insert Area from Library..."
            EditLoad TreeViewX.SelectedItem.Tag, bdEditArea
    End Select
End Sub

Private Sub mnuEditNewObj_Click(Index As Integer)
    Select Case mnuEditNewObj(Index).Caption
        Case "New Map"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditMap
        Case "New Encounter"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditEncounter
        Case "New Creature"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditCreature
        Case "New Item"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditItem
        Case "New Trigger"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditTrigger
        Case "New Conversation"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditConvo
        Case "New Topic"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditTopic
        Case "New Theme"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditTheme
        Case "New TileSet"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditTileSet
        Case "New Tile"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditTile
        Case "New EntryPoint"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditEntryPoint
        Case "New Factoid"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditFactoid
        Case "New Description"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditFactoid
        Case "New Journal Entry"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditJournal
        Case "New Area"
            EditAdd TreeViewX.SelectedItem.Tag, bdEditArea
    End Select
End Sub

Private Sub mnuEditCopy_Click()
    If Screen.ActiveControl.Name = "tvwProject" Or Screen.ActiveControl.Name = "tvwTome" Then
        EditCopy TreeViewX.SelectedItem.Tag
    End If
End Sub

Private Sub mnuEditCut_Click()
    If Screen.ActiveControl.Name = "tvwProject" Or Screen.ActiveControl.Name = "tvwTome" Then
        EditCut TreeViewX.SelectedItem.Tag
    End If
End Sub

Private Sub mnuEditPaste_Click()
    If Screen.ActiveControl.Name = "tvwProject" Or Screen.ActiveControl.Name = "tvwTome" Then
        EditPaste TreeViewX.SelectedItem.Tag
    End If
End Sub

Private Sub mnuEditProperties_Click()
    EditProperties TreeViewX.SelectedItem.Tag
End Sub

Private Sub mnuEditSave_Click()
    Select Case mnuEditSave.Caption
        Case "Save Map to Library..."
            EditSave TreeViewX.SelectedItem.Tag, bdEditMap
        Case "Save Encounter to Library..."
            EditSave TreeViewX.SelectedItem.Tag, bdEditEncounter
        Case "Save Creature to Library..."
            EditSave TreeViewX.SelectedItem.Tag, bdEditCreature
        Case "Save Item to Library..."
            EditSave TreeViewX.SelectedItem.Tag, bdEditItem
        Case "Save Trigger to Library..."
            EditSave TreeViewX.SelectedItem.Tag, bdEditTrigger
        Case "Save Conversation to Library..."
            EditSave TreeViewX.SelectedItem.Tag, bdEditConvo
        Case "Save Theme to Library..."
            EditSave TreeViewX.SelectedItem.Tag, bdEditTheme
        Case "Save Area to Library..."
            EditSave TreeViewX.SelectedItem.Tag, bdEditArea
    End Select
End Sub

Private Sub mnuFileExit_Click()
    Dim rc As Integer
    EndGame rc
    If rc = False Then
        Unload Me
    End If
End Sub

Private Sub mnuFileNewTome_Click()
    NewTome
End Sub

Private Sub mnuFileOpenTome_Click()
    OpenTome
End Sub

Private Sub mnuFileSaveTome_Click()
    If Tome.FileName = "default.tom" Then
        SaveTomeAs
    Else
        SaveTome Tome.LoadPath & "\" & Tome.FileName
    End If
End Sub

Private Sub mnuFileSaveTomeAs_Click()
    SaveTomeAs
End Sub

Private Sub mnuHelpAbout_Click()
    frmAbout.Show
End Sub

Private Sub mnuOptionsShowEncounters_Click()
    Dim c As Integer
    mnuOptionsShowEncounters.Checked = (mnuOptionsShowEncounters.Checked = False)
    OptionShowEncounters = mnuOptionsShowEncounters.Checked
    ' Redraw all open Map windows
    For c = 0 To Forms.Count - 1
        If Right(Forms(c).Tag, 7) = "Graphic" Then
            Forms(c).DrawMap
        End If
    Next c
End Sub

Private Sub mnuSearchClearBuffer_Click()
    Set CopyBufferSet = New Collection
    Set CopyBufferTags = New Collection
    If frmSearch.Visible = True Then
        frmSearch.ReplaceList
    End If
End Sub

Private Sub mnuSearchFind_Click()
    frmSearch.ReplaceList
    frmSearch.Show
End Sub

Private Sub mnuSearchFindNext_Click()
    frmSearch.FindNext False
    frmSearch.Show
End Sub

Private Sub mnuSearchReplace_Click()
    frmSearch.ReplaceList
    frmSearch.Show
End Sub

Private Sub mnuWindowArrangeIcons_Click()
    frmMDI.Arrange vbArrangeIcons
End Sub

Private Sub mnuWindowCascade_Click()
    frmMDI.Arrange vbCascade
End Sub

Private Sub mnuWindowHorizontally_Click()
    frmMDI.Arrange vbTileHorizontal
End Sub

Private Sub mnuWindowVertically_Click()
    frmMDI.Arrange vbTileVertical
End Sub

Private Sub tlbMenu_ButtonClick(ByVal Button As ComctlLib.Button)
    Select Case Button.Key
        Case "New"
            mnuFileNewTome_Click
        Case "Open"
            mnuFileOpenTome_Click
        Case "Save"
            mnuFileSaveTome_Click
        Case "Cut"
            mnuEditCut_Click
        Case "Copy"
            mnuEditCopy_Click
        Case "Paste"
            mnuEditPaste_Click
        Case "Edit"
            mnuEditProperties_Click
        Case "Run"
            RunTome
    End Select
End Sub
