VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmTome 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Tome Properties"
   ClientHeight    =   4005
   ClientLeft      =   45
   ClientTop       =   360
   ClientWidth     =   5895
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   ScaleHeight     =   4005
   ScaleWidth      =   5895
   Begin VB.Frame fraTome 
      BorderStyle     =   0  'None
      Height          =   3015
      Index           =   0
      Left            =   120
      TabIndex        =   0
      Top             =   420
      Width           =   5655
      Begin VB.Frame Frame3 
         Caption         =   "Current Location"
         Height          =   735
         Left            =   3660
         TabIndex        =   32
         Top             =   2160
         Width           =   1935
         Begin VB.TextBox txtAtY 
            Height          =   285
            Left            =   1440
            TabIndex        =   34
            Text            =   "999"
            Top             =   300
            Width           =   375
         End
         Begin VB.TextBox txtAtX 
            Height          =   285
            Left            =   540
            TabIndex        =   33
            Text            =   "999"
            Top             =   300
            Width           =   375
         End
         Begin VB.Label Label1 
            Caption         =   "At Y"
            Height          =   195
            Index           =   1
            Left            =   1020
            TabIndex        =   36
            Top             =   360
            Width           =   375
         End
         Begin VB.Label Label1 
            Caption         =   "At X"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   35
            Top             =   360
            Width           =   375
         End
      End
      Begin VB.Frame Frame1 
         Caption         =   "Description"
         Height          =   2895
         Left            =   60
         TabIndex        =   2
         Top             =   0
         Width           =   3495
         Begin VB.TextBox txtPartyAvgLevel 
            Height          =   285
            Left            =   660
            TabIndex        =   40
            Text            =   "999"
            Top             =   2520
            Width           =   375
         End
         Begin VB.TextBox txtPartySize 
            Height          =   285
            Left            =   120
            TabIndex        =   39
            Text            =   "999"
            Top             =   2520
            Width           =   375
         End
         Begin VB.TextBox txtYear 
            Height          =   285
            Left            =   2820
            MaxLength       =   5
            TabIndex        =   26
            Text            =   "99999"
            Top             =   2520
            Width           =   555
         End
         Begin VB.TextBox txtMoon 
            Height          =   285
            Left            =   2280
            TabIndex        =   24
            Text            =   "999"
            Top             =   2520
            Width           =   375
         End
         Begin VB.TextBox txtCycle 
            Height          =   285
            Left            =   1740
            TabIndex        =   22
            Text            =   "999"
            Top             =   2520
            Width           =   375
         End
         Begin VB.TextBox txtTurn 
            Height          =   285
            Left            =   1200
            TabIndex        =   20
            Text            =   "999"
            Top             =   2520
            Width           =   375
         End
         Begin VB.CheckBox chkOnAdventure 
            Caption         =   "On Adventure"
            Height          =   195
            Left            =   2040
            TabIndex        =   13
            Top             =   240
            Width           =   1335
         End
         Begin VB.TextBox txtComments 
            Height          =   1155
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   4
            Text            =   "Am_TomeProp.frx":0000
            Top             =   1080
            Width           =   3255
         End
         Begin VB.TextBox txtName 
            Height          =   285
            Left            =   120
            TabIndex        =   3
            Text            =   "123456789012345678901234567890"
            Top             =   480
            Width           =   3255
         End
         Begin VB.Label Label1 
            Caption         =   "AvgLvl"
            Height          =   195
            Index           =   7
            Left            =   600
            TabIndex        =   42
            Top             =   2280
            Width           =   585
         End
         Begin VB.Label Label1 
            Caption         =   "Party"
            Height          =   195
            Index           =   8
            Left            =   120
            TabIndex        =   41
            Top             =   2280
            Width           =   435
         End
         Begin VB.Label Label1 
            Caption         =   "Year"
            Height          =   195
            Index           =   6
            Left            =   2820
            TabIndex        =   27
            Top             =   2280
            Width           =   435
         End
         Begin VB.Label Label1 
            Caption         =   "Moon"
            Height          =   195
            Index           =   5
            Left            =   2280
            TabIndex        =   25
            Top             =   2280
            Width           =   435
         End
         Begin VB.Label Label1 
            Caption         =   "Day"
            Height          =   195
            Index           =   4
            Left            =   1740
            TabIndex        =   23
            Top             =   2280
            Width           =   435
         End
         Begin VB.Label Label1 
            Caption         =   "Turn"
            Height          =   195
            Index           =   3
            Left            =   1200
            TabIndex        =   21
            Top             =   2280
            Width           =   375
         End
         Begin VB.Label Label1 
            Caption         =   "Comments"
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   6
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label lblName 
            Caption         =   "Name"
            Height          =   195
            Index           =   1
            Left            =   120
            TabIndex        =   5
            Top             =   240
            Width           =   615
         End
      End
      Begin VB.Frame Frame2 
         Caption         =   "Starting Location"
         Height          =   2115
         Left            =   3660
         TabIndex        =   1
         Top             =   0
         Width           =   1935
         Begin VB.ComboBox cmbEntryPoints 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   38
            Top             =   1680
            Width           =   1695
         End
         Begin VB.ComboBox cmbMaps 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   37
            Top             =   1080
            Width           =   1695
         End
         Begin VB.ComboBox cmbAreas 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   31
            Top             =   480
            Width           =   1695
         End
         Begin VB.Label lblName 
            Caption         =   "EntryPoint on Map"
            Height          =   195
            Index           =   3
            Left            =   120
            TabIndex        =   30
            Top             =   1440
            Width           =   1695
         End
         Begin VB.Label lblName 
            Caption         =   "Map in Area"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   12
            Top             =   840
            Width           =   1695
         End
         Begin VB.Label lblName 
            Caption         =   "Area"
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   11
            Top             =   240
            Width           =   615
         End
      End
   End
   Begin VB.Frame fraTome 
      BorderStyle     =   0  'None
      Height          =   2895
      Index           =   1
      Left            =   180
      TabIndex        =   14
      Top             =   420
      Width           =   5595
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Enabled         =   0   'False
         Height          =   315
         Left            =   4440
         TabIndex        =   29
         Top             =   1800
         Width           =   1095
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Enabled         =   0   'False
         Height          =   315
         Left            =   4440
         TabIndex        =   28
         Top             =   1380
         Width           =   1095
      End
      Begin VB.ListBox lstThings 
         Height          =   2400
         Left            =   0
         TabIndex        =   18
         Top             =   360
         Width           =   4335
      End
      Begin VB.CommandButton btnEdit 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Edit..."
         Height          =   315
         Left            =   4440
         TabIndex        =   17
         Top             =   2400
         Width           =   1095
      End
      Begin VB.CommandButton btnInsert 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "New"
         Height          =   315
         Left            =   4440
         TabIndex        =   16
         Top             =   360
         Width           =   1095
      End
      Begin VB.CommandButton btnDelete 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Delete"
         Height          =   315
         Left            =   4440
         TabIndex        =   15
         Top             =   780
         Width           =   1095
      End
      Begin VB.Label lblAttached 
         Caption         =   "StartUp Triggers for Tome"
         Height          =   195
         Left            =   0
         TabIndex        =   19
         Top             =   60
         Width           =   4335
      End
   End
   Begin VB.CommandButton btnApply 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Apply"
      Enabled         =   0   'False
      Height          =   315
      Left            =   4740
      TabIndex        =   10
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2340
      TabIndex        =   9
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3540
      TabIndex        =   8
      Top             =   3600
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabTomeProp 
      Height          =   3435
      Left            =   60
      TabIndex        =   7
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
            Caption         =   "Party"
            Key             =   ""
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Journal"
            Key             =   ""
            Object.Tag             =   "3"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab4 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Factoids"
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
            Caption         =   "Areas"
            Key             =   ""
            Object.Tag             =   "6"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmTome"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim TomeX As Tome
Dim Dirty As Integer
Const bdGeneral As Integer = 1
Const bdParty As Integer = 2
Const bdJournal As Integer = 3
Const bdFactoid As Integer = 4
Const bdTrigger As Integer = 5
Const bdArea As Integer = 6

Private Sub CopyThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTomeProp.SelectedItem.Tag
            Case bdTrigger
                frmMDI.EditCopy Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdParty
                frmMDI.EditCopy Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdJournal
                frmMDI.EditCopy Me.Tag & "J" & lstThings.ItemData(lstThings.ListIndex)
            Case bdFactoid
                frmMDI.EditCopy Me.Tag & "F" & lstThings.ItemData(lstThings.ListIndex)
            Case bdArea
                frmMDI.EditCopy Me.Tag & "A" & lstThings.ItemData(lstThings.ListIndex)
        End Select
        btnPaste.Enabled = True
    End If
End Sub

Private Sub CutThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTomeProp.SelectedItem.Tag
            Case bdTrigger
                frmMDI.EditCut Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdParty
                frmMDI.EditCut Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdJournal
                frmMDI.EditCut Me.Tag & "J" & lstThings.ItemData(lstThings.ListIndex)
            Case bdFactoid
                frmMDI.EditCut Me.Tag & "F" & lstThings.ItemData(lstThings.ListIndex)
            Case bdArea
                frmMDI.EditCut Me.Tag & "A" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub UpdateTome()
    TomeX.Name = txtName.Text
    TomeX.OnAdventure = chkOnAdventure.Value * CInt(True)
    TomeX.Comments = txtComments.Text
    If cmbAreas.ListIndex > -1 Then
        TomeX.AreaIndex = cmbAreas.ItemData(cmbAreas.ListIndex)
    End If
    If cmbMaps.ListIndex > -1 Then
        TomeX.MapIndex = cmbMaps.ItemData(cmbMaps.ListIndex)
    End If
    If cmbEntryPoints.ListIndex > -1 Then
        TomeX.EntryIndex = cmbEntryPoints.ItemData(cmbEntryPoints.ListIndex)
    End If
    TomeX.MapX = Val(txtAtX.Text)
    TomeX.MapY = Val(txtAtY.Text)
    TomeX.PartySize = Val(txtPartySize.Text)
    TomeX.PartyAvgLevel = Val(txtPartyAvgLevel.Text)
    TomeX.Turn = Val(txtTurn.Text)
    TomeX.Cycle = Val(txtCycle.Text)
    TomeX.Moon = Val(txtMoon.Text)
    TomeX.Year = Val(txtYear.Text)
    ' Show Name in TreeView
    frmProject.lblProjectTome.Caption = "Tome: " & TomeX.Name
    TreeViewX.Nodes(Me.Tag).Text = TomeX.Name
    SetDirty False
End Sub

Public Sub ShowTome(InTree As TreeView, InTome As Tome)
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set TomeX = InTome
    txtName.Text = TomeX.Name
    chkOnAdventure.Value = TomeX.OnAdventure * CInt(True)
    txtComments.Text = TomeX.Comments
    txtAtX.Text = TomeX.MapX
    txtAtY.Text = TomeX.MapY
    txtPartySize.Text = TomeX.PartySize
    txtPartyAvgLevel.Text = TomeX.PartyAvgLevel
    txtTurn.Text = TomeX.Turn
    txtCycle.Text = TomeX.Cycle
    txtMoon.Text = TomeX.Moon
    txtYear.Text = TomeX.Year
    ListAreas
    frmMDI.SetupMenu frmProject.TomeList, frmProject.tvwTome, frmProject.tvwTome.SelectedItem.Tag
    frmMDI.Dirty = OldDirt
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Private Sub btnApply_Click()
    UpdateTome
End Sub

Private Sub btnCancel_Click()
    Unload Me
End Sub

Private Sub btnEdit_Click()
    EditThing
End Sub

Private Sub btnInsert_Click()
    InsertThing
End Sub

Private Sub btnOk_Click()
    UpdateTome
    Unload Me
End Sub

Public Sub ListJournals()
    Dim c As Integer
    If tabTomeProp.SelectedItem.Tag = bdJournal Then
        lblAttached.Caption = "Journals for Tome"
        lstThings.Clear
        For c = 1 To TomeX.Journals.Count
            lstThings.AddItem TomeX.Journals(c).Text
            lstThings.ItemData(lstThings.NewIndex) = TomeX.Journals(c).Index
        Next c
    End If
End Sub

Public Sub ListFactoids()
    Dim c As Integer
    If tabTomeProp.SelectedItem.Tag = bdFactoid Then
        lblAttached.Caption = "Factoids for Tome"
        lstThings.Clear
        For c = 1 To TomeX.Factoids.Count
            lstThings.AddItem TomeX.Factoids(c).Text
            lstThings.ItemData(lstThings.NewIndex) = TomeX.Factoids(c).Index
        Next c
    End If
End Sub

Public Sub ListCreatures()
    Dim c As Integer
    If tabTomeProp.SelectedItem.Tag = bdParty Then
        lblAttached.Caption = "Party Members for Tome"
        lstThings.Clear
        For c = 1 To TomeX.Creatures.Count
            lstThings.AddItem TomeX.Creatures(c).Name
            lstThings.ItemData(lstThings.NewIndex) = TomeX.Creatures(c).Index
        Next c
    End If
End Sub

Public Sub ListTriggers()
    Dim c As Integer
    If tabTomeProp.SelectedItem.Tag = bdTrigger Then
        lblAttached.Caption = "Party Triggers for Tome"
        lstThings.Clear
        For c = 1 To TomeX.Triggers.Count
            lstThings.AddItem TriggerName(TomeX.Triggers(c).TriggerType)
            lstThings.ItemData(lstThings.NewIndex) = TomeX.Triggers(c).Index
        Next c
    End If
End Sub

Public Sub ListAreas()
    Dim c As Integer
    cmbAreas.Clear
    For c = 1 To TomeX.Areas.Count
        cmbAreas.AddItem TomeX.Areas(c).Name
        cmbAreas.ItemData(cmbAreas.NewIndex) = TomeX.Areas(c).Index
        If TomeX.AreaIndex = TomeX.Areas(c).Index Then
            cmbAreas.ListIndex = c - 1
        End If
    Next c
    cmbAreas_Click
    If tabTomeProp.SelectedItem.Tag = bdArea Then
        lblAttached.Caption = "Areas for Tome:"
        lstThings.Clear
        For c = 1 To TomeX.Areas.Count
            lstThings.AddItem TomeX.Areas(c).Name
            lstThings.ItemData(lstThings.NewIndex) = TomeX.Areas(c).Index
        Next c
    End If
End Sub

Private Sub InsertThing()
    Select Case tabTomeProp.SelectedItem.Tag
        Case bdTrigger
            frmMDI.EditAdd Me.Tag & "Triggers", bdEditTrigger
        Case bdParty
            frmMDI.EditAdd Me.Tag & "Party", bdEditCreature
        Case bdJournal
            frmMDI.EditAdd Me.Tag & "Journals", bdEditJournal
        Case bdFactoid
            frmMDI.EditAdd Me.Tag & "Factoids", bdEditJournal
        Case bdArea
            frmMDI.EditAdd Me.Tag & "Areas", bdEditArea
    End Select
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTomeProp.SelectedItem.Tag
            Case bdTrigger
                frmMDI.EditProperties Me.Tag & "TriggersT" & lstThings.ItemData(lstThings.ListIndex)
            Case bdParty
                frmMDI.EditProperties Me.Tag & "PartyX" & lstThings.ItemData(lstThings.ListIndex)
            Case bdJournal
                frmMDI.EditProperties Me.Tag & "JournalF" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub PasteThing()
    Select Case tabTomeProp.SelectedItem.Tag
        Case bdTrigger
            If frmMDI.BufferType = bdEditTrigger Then
                frmMDI.EditPaste Me.Tag & "Triggers"
            End If
        Case bdParty
            If frmMDI.BufferType = bdEditCreature Then
                frmMDI.EditPaste Me.Tag & "Party"
            End If
        Case bdJournal
            If frmMDI.BufferType = bdEditFactoid Then
                frmMDI.EditPaste Me.Tag & "Journal"
            End If
    End Select
End Sub

Private Sub chkOnAdventure_Click()
    SetDirty True
End Sub

Private Sub cmbAreas_Click()
    Dim c As Integer, AreaX As Area
    If cmbAreas.ListIndex > -1 Then
        Set AreaX = TomeX.Areas("A" & cmbAreas.ItemData(cmbAreas.ListIndex))
        frmMDI.OpenArea AreaX
        cmbMaps.Clear
        For c = 1 To AreaX.Plot.Maps.Count
            cmbMaps.AddItem AreaX.Plot.Maps(c).Name
            cmbMaps.ItemData(cmbMaps.NewIndex) = AreaX.Plot.Maps(c).Index
            If TomeX.MapIndex = AreaX.Plot.Maps(c).Index Then
                cmbMaps.ListIndex = c - 1
            End If
        Next c
        cmbMaps_Click
    End If
End Sub

Private Sub cmbMaps_Click()
    Dim c As Integer, MapX As Map
    If cmbMaps.ListIndex > -1 Then
        Set MapX = TomeX.Areas("A" & cmbAreas.ItemData(cmbAreas.ListIndex)).Plot.Maps("M" & cmbMaps.ItemData(cmbMaps.ListIndex))
        cmbEntryPoints.Clear
        For c = 1 To MapX.EntryPoints.Count
            cmbEntryPoints.AddItem MapX.EntryPoints(c).Name & " (" & MapX.EntryPoints(c).MapX & "," & MapX.EntryPoints(c).MapY & ")"
            cmbEntryPoints.ItemData(cmbEntryPoints.NewIndex) = MapX.EntryPoints(c).Index
            If TomeX.EntryIndex = MapX.EntryPoints(c).Index Then
                cmbEntryPoints.ListIndex = c - 1
            End If
        Next c
    End If
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub tabTomeProp_Click()
    Select Case tabTomeProp.SelectedItem.Tag
        Case bdGeneral
            fraTome(0).ZOrder 0
        Case bdParty
            fraTome(1).ZOrder 0
            ListCreatures
        Case bdJournal
            fraTome(1).ZOrder 0
            ListJournals
        Case bdFactoid
            fraTome(1).ZOrder 0
            ListFactoids
        Case bdTrigger
            fraTome(1).ZOrder 0
            ListTriggers
        Case bdArea
            fraTome(1).ZOrder 0
            ListAreas
    End Select
End Sub

Private Sub txtAtX_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtAtX_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtAtY_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtAtY_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtComments_Change()
    SetDirty True
End Sub

Private Sub txtCycle_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtCycle_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtPartyAvgLevel_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtPartyAvgLevel_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtPartySize_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtPartySize_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtMoon_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtMoon_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtName_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtTurn_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtTurn_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtYear_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtYear_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub
