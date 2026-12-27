VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmThemeProp 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Theme Properties"
   ClientHeight    =   4005
   ClientLeft      =   45
   ClientTop       =   375
   ClientWidth     =   5925
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   ScaleHeight     =   4005
   ScaleWidth      =   5925
   Begin VB.Frame fraTheme 
      BorderStyle     =   0  'None
      Height          =   3015
      Index           =   0
      Left            =   120
      TabIndex        =   10
      Top             =   420
      Width           =   5655
      Begin VB.Frame Frame3 
         Caption         =   "ReGenerate Theme"
         Height          =   2895
         Left            =   3780
         TabIndex        =   18
         Top             =   0
         Width           =   1815
         Begin VB.ComboBox cmbPartyAvgLevel 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   27
            Top             =   2040
            Width           =   1620
         End
         Begin VB.ComboBox cmbPartySize 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   25
            Top             =   1440
            Width           =   1620
         End
         Begin VB.ComboBox cmbMapStyle 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   24
            Top             =   840
            Width           =   1620
         End
         Begin VB.TextBox txtCoverage 
            Height          =   285
            Left            =   1200
            TabIndex        =   20
            Text            =   "999"
            Top             =   300
            Width           =   375
         End
         Begin VB.CommandButton btnReGen 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "ReGen Now"
            Height          =   315
            Left            =   360
            TabIndex        =   19
            Top             =   2460
            Width           =   1095
         End
         Begin VB.Label Label3 
            Caption         =   "Party Avg Level"
            Height          =   195
            Left            =   120
            TabIndex        =   28
            Top             =   1800
            Width           =   1395
         End
         Begin VB.Label Label2 
            Caption         =   "Party Size"
            Height          =   195
            Left            =   120
            TabIndex        =   26
            Top             =   1200
            Width           =   1395
         End
         Begin VB.Label Label7 
            Caption         =   "Map Style"
            Height          =   195
            Left            =   120
            TabIndex        =   23
            Top             =   600
            Width           =   1395
         End
         Begin VB.Label lblName 
            Caption         =   "Encounters"
            Height          =   195
            Index           =   0
            Left            =   240
            TabIndex        =   21
            Top             =   330
            Width           =   855
         End
      End
      Begin VB.Frame Frame1 
         Caption         =   "Description"
         Height          =   2895
         Left            =   60
         TabIndex        =   11
         Top             =   0
         Width           =   3615
         Begin VB.CheckBox chkMajorTheme 
            Caption         =   "Major Theme?"
            Height          =   195
            Left            =   2175
            TabIndex        =   29
            Top             =   270
            Width           =   1365
         End
         Begin VB.CheckBox chkStoryTheme 
            Caption         =   "Is a Quest?"
            Height          =   195
            Left            =   960
            TabIndex        =   22
            Top             =   270
            Width           =   1185
         End
         Begin VB.TextBox txtName 
            Height          =   285
            Left            =   120
            TabIndex        =   13
            Text            =   "123456789012345678901234567890"
            Top             =   540
            Width           =   3375
         End
         Begin VB.TextBox txtComments 
            Height          =   1575
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   12
            Text            =   "Am_ThemeProp.frx":0000
            Top             =   1140
            Width           =   3375
         End
         Begin VB.Label lblName 
            Caption         =   "Name"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   15
            Top             =   300
            Width           =   615
         End
         Begin VB.Label Label1 
            Caption         =   "Comments"
            Height          =   195
            Index           =   7
            Left            =   120
            TabIndex        =   14
            Top             =   900
            Width           =   1215
         End
      End
   End
   Begin VB.Frame fraTheme 
      BorderStyle     =   0  'None
      Height          =   2895
      Index           =   1
      Left            =   180
      TabIndex        =   4
      Top             =   420
      Width           =   5595
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Height          =   315
         Left            =   4440
         TabIndex        =   17
         Top             =   1800
         Width           =   1095
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Height          =   315
         Left            =   4440
         TabIndex        =   16
         Top             =   1380
         Width           =   1095
      End
      Begin VB.CommandButton btnCut 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Cut"
         Height          =   315
         Left            =   4440
         TabIndex        =   8
         Top             =   960
         Width           =   1095
      End
      Begin VB.CommandButton btnInsert 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "New"
         Height          =   315
         Left            =   4440
         TabIndex        =   7
         Top             =   360
         Width           =   1095
      End
      Begin VB.CommandButton btnEdit 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Edit..."
         Height          =   315
         Left            =   4440
         TabIndex        =   6
         Top             =   2400
         Width           =   1095
      End
      Begin VB.ListBox lstThings 
         Height          =   2400
         Left            =   0
         TabIndex        =   5
         Top             =   360
         Width           =   4335
      End
      Begin VB.Label lblAttached 
         Caption         =   "Themes Attached to Map"
         Height          =   195
         Left            =   0
         TabIndex        =   9
         Top             =   60
         Width           =   4335
      End
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3540
      TabIndex        =   2
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2340
      TabIndex        =   1
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnApply 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Apply"
      Enabled         =   0   'False
      Height          =   315
      Left            =   4740
      TabIndex        =   0
      Top             =   3600
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabThemeProp 
      Height          =   3435
      Left            =   60
      TabIndex        =   3
      Top             =   60
      Width           =   5775
      _ExtentX        =   10186
      _ExtentY        =   6059
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   6
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Encounters"
            Key             =   ""
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Creatures"
            Key             =   ""
            Object.Tag             =   "3"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab4 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Items"
            Key             =   ""
            Object.Tag             =   "4"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab5 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Triggers"
            Key             =   ""
            Object.Tag             =   "5"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab6 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Descriptions"
            Key             =   ""
            Object.Tag             =   "6"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmThemeProp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim MapX As Map
Dim ThemeX As Theme
Dim Dirty As Integer

Const bdGeneral = 1
Const bdEncounters = 2
Const bdCreatures = 3
Const bdItems = 4
Const bdTriggers = 5
Const bdFactoids = 6

Private Sub InitGame()
    ' Map Style
    cmbMapStyle.AddItem "Town"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 0
    cmbMapStyle.AddItem "Wilderness"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 1
    cmbMapStyle.AddItem "Building"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 2
    cmbMapStyle.AddItem "Dungeon"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 3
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

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Private Sub InsertThing()
    Select Case tabThemeProp.SelectedItem.Tag
        Case bdEncounters
            frmMDI.EditAdd Me.Tag, bdEditEncounter
        Case bdCreatures
            frmMDI.EditAdd Me.Tag, bdEditCreature
        Case bdItems
            frmMDI.EditAdd Me.Tag, bdEditItem
        Case bdTriggers
            frmMDI.EditAdd Me.Tag, bdEditTrigger
        Case bdFactoids
            frmMDI.EditAdd Me.Tag, bdEditFactoid
    End Select
End Sub

Private Sub CutThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabThemeProp.SelectedItem.Tag
            Case bdEncounters
                frmMDI.EditCut Me.Tag & "E" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditCut Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCut Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTriggers
                frmMDI.EditCut Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdFactoids
                frmMDI.EditCut Me.Tag & "F" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub CopyThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabThemeProp.SelectedItem.Tag
            Case bdEncounters
                frmMDI.EditCopy Me.Tag & "E" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditCopy Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCopy Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTriggers
                frmMDI.EditCopy Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdFactoids
                frmMDI.EditCopy Me.Tag & "F" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub PasteThing()
    Select Case tabThemeProp.SelectedItem.Tag
        Case bdEncounters
            If frmMDI.BufferType = bdEditEncounter Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdCreatures
            If frmMDI.BufferType = bdEditCreature Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdItems
            If frmMDI.BufferType = bdEditItem Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdTriggers
            If frmMDI.BufferType = bdEditTrigger Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdFactoids
            If frmMDI.BufferType = bdEditFactoid Then
                frmMDI.EditPaste Me.Tag
            End If
     End Select
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabThemeProp.SelectedItem.Tag
            Case bdEncounters
                frmMDI.EditProperties Me.Tag & "E" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditProperties Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditProperties Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTriggers
                frmMDI.EditProperties Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdFactoids
                frmMDI.EditProperties Me.Tag & "F" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Public Sub ListEncounters()
    Dim c As Integer
    If tabThemeProp.SelectedItem.Tag = bdEncounters Then
        lblAttached.Caption = "Encounters Attached to Theme"
        lstThings.Clear
        For c = 1 To ThemeX.Encounters.Count
            lstThings.AddItem ThemeX.Encounters(c).Name
            lstThings.ItemData(lstThings.NewIndex) = ThemeX.Encounters(c).Index
        Next c
    End If
End Sub

Public Sub ListCreatures()
    Dim c As Integer
    If tabThemeProp.SelectedItem.Tag = bdCreatures Then
        lblAttached.Caption = "Creatures Attached to Theme"
        lstThings.Clear
        For c = 1 To ThemeX.Creatures.Count
            lstThings.AddItem ThemeX.Creatures(c).Name
            lstThings.ItemData(lstThings.NewIndex) = ThemeX.Creatures(c).Index
        Next c
    End If
End Sub

Public Sub ListItems()
    Dim c As Integer
    If tabThemeProp.SelectedItem.Tag = bdItems Then
        lblAttached.Caption = "Items Attached to Theme"
        lstThings.Clear
        For c = 1 To ThemeX.Items.Count
            lstThings.AddItem ThemeX.Items(c).Name
            lstThings.ItemData(lstThings.NewIndex) = ThemeX.Items(c).Index
        Next c
    End If
End Sub

Public Sub ListTriggers()
    Dim c As Integer
    If tabThemeProp.SelectedItem.Tag = bdTriggers Then
        lblAttached.Caption = "Triggers Attached to Theme"
        lstThings.Clear
        For c = 1 To ThemeX.Triggers.Count
            lstThings.AddItem ThemeX.Triggers(c).Name
            lstThings.ItemData(lstThings.NewIndex) = ThemeX.Triggers(c).Index
        Next c
    End If
End Sub

Public Sub ListFactoids()
    Dim c As Integer
    If tabThemeProp.SelectedItem.Tag = bdFactoids Then
        lblAttached.Caption = "Descriptions Attached to Theme"
        lstThings.Clear
        For c = 1 To ThemeX.Factoids.Count
            lstThings.AddItem ThemeX.Factoids(c).Text
            lstThings.ItemData(lstThings.NewIndex) = ThemeX.Factoids(c).Index
        Next c
    End If
End Sub

Private Sub UpdateTheme()
    ThemeX.Name = txtName.Text
    ThemeX.Comments = txtComments.Text
    ThemeX.Coverage = Val(txtCoverage.Text)
    ThemeX.IsQuest = chkStoryTheme.Value * CInt(True)
    ThemeX.IsMajorTheme = chkMajorTheme.Value * CInt(True)
    ThemeX.MapStyle = cmbMapStyle.ItemData(cmbMapStyle.ListIndex)
    ThemeX.PartySize = cmbPartySize.ItemData(cmbPartySize.ListIndex)
    ThemeX.PartyAvgLevel = cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.ListIndex)
    TreeViewX.Nodes(Me.Tag).Text = ThemeX.Name
    SetDirty False
End Sub

Public Sub ShowTheme(InTree As TreeView, InMap As Map, InTheme As Theme)
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set MapX = InMap
    Set ThemeX = InTheme
    Me.Caption = "Theme [" & ThemeX.Name & "]"
    txtName.Text = ThemeX.Name
    txtComments.Text = ThemeX.Comments
    txtCoverage.Text = ThemeX.Coverage
    chkStoryTheme.Value = ThemeX.IsQuest * CInt(True)
    chkMajorTheme.Value = ThemeX.IsMajorTheme * CInt(True)
    cmbMapStyle.ListIndex = ThemeX.MapStyle
    cmbPartySize.ListIndex = ThemeX.PartySize
    cmbPartyAvgLevel.ListIndex = ThemeX.PartyAvgLevel
    frmMDI.Dirty = OldDirt
End Sub

Private Sub btnApply_Click()
    UpdateTheme
    ShowTheme TreeViewX, MapX, ThemeX
End Sub

Private Sub btnCopy_Click()
    CopyThing
End Sub

Private Sub btnCut_Click()
    CutThing
End Sub

Private Sub btnEdit_Click()
    EditThing
End Sub

Private Sub btnInsert_Click()
    InsertThing
End Sub

Private Sub btnOk_Click()
    UpdateTheme
    Unload Me
End Sub

Private Sub btnCancel_Click()
    Unload Me
End Sub

Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub btnReGen_Click()
    Dim EncounterX As Encounter
    Screen.MousePointer = 11
    UpdateTheme
    ' ReGen Encounters for this Theme
    modDungeonMaker.ThemeMap MapX, ThemeX
    frmMDI.OpenArea frmMDI.Area
    Screen.MousePointer = 0
    MsgBox ThemeX.Name & " is finished!", vbOKOnly, "RuneSword Theme Generator"
End Sub

Private Sub chkMajorTheme_Click()
    SetDirty True
End Sub

Private Sub chkStoryTheme_Click()
    SetDirty True
End Sub

Private Sub cmbMapStyle_Click()
    SetDirty True
End Sub

Private Sub cmbPartyAvgLevel_Click()
    SetDirty True
End Sub

Private Sub cmbPartySize_Click()
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub tabThemeProp_Click()
    Select Case tabThemeProp.SelectedItem.Tag
        Case bdGeneral
            fraTheme(0).ZOrder 0
        Case bdEncounters
            fraTheme(1).ZOrder 0
            ListEncounters
        Case bdCreatures
            fraTheme(1).ZOrder 0
            ListCreatures
        Case bdItems
            fraTheme(1).ZOrder 0
            ListItems
        Case bdTriggers
            fraTheme(1).ZOrder 0
            ListTriggers
        Case bdFactoids
            fraTheme(1).ZOrder 0
            ListFactoids
    End Select
End Sub

Private Sub txtComments_Change()
    SetDirty True
End Sub

Private Sub txtCoverage_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtCoverage_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub
