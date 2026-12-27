VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmTriggerProp 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Trigger Properties"
   ClientHeight    =   6210
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   11070
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   ScaleHeight     =   6210
   ScaleWidth      =   11070
   Begin VB.CommandButton btnEdit 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Edit..."
      Height          =   315
      Left            =   9780
      TabIndex        =   48
      Top             =   1140
      Width           =   1095
   End
   Begin VB.TextBox txtStatements 
      BeginProperty Font 
         Name            =   "Courier New"
         Size            =   9
         Charset         =   0
         Weight          =   400
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      Height          =   4935
      Left            =   5100
      MultiLine       =   -1  'True
      ScrollBars      =   3  'Both
      TabIndex        =   32
      Text            =   "frmTriggerProp.frx":0000
      Top             =   600
      Width           =   4575
   End
   Begin VB.ListBox lstThings 
      Height          =   4935
      Left            =   5100
      TabIndex        =   47
      Top             =   600
      Width           =   4575
   End
   Begin VB.Frame fraStatementEditor 
      Caption         =   "Statement Editor"
      Height          =   2415
      Left            =   60
      TabIndex        =   37
      Top             =   3300
      Width           =   4815
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   3
         ItemData        =   "frmTriggerProp.frx":00A8
         Left            =   900
         List            =   "frmTriggerProp.frx":00AA
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   57
         Top             =   1980
         Visible         =   0   'False
         Width           =   1515
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   3
         Left            =   2460
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   56
         Top             =   1980
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.CommandButton btnUpdate 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Update >>"
         Height          =   315
         Left            =   3600
         TabIndex        =   55
         Top             =   300
         Width           =   1095
      End
      Begin VB.ComboBox cmbOp 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   1
         ItemData        =   "frmTriggerProp.frx":00AC
         Left            =   180
         List            =   "frmTriggerProp.frx":00B3
         Style           =   2  'Dropdown List
         TabIndex        =   46
         Top             =   1560
         Visible         =   0   'False
         Width           =   675
      End
      Begin VB.ComboBox cmbStatement 
         Height          =   315
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   45
         Top             =   300
         Width           =   2235
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   2
         Left            =   2460
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   44
         Top             =   1560
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   2
         ItemData        =   "frmTriggerProp.frx":00BD
         Left            =   900
         List            =   "frmTriggerProp.frx":00BF
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   43
         Top             =   1560
         Visible         =   0   'False
         Width           =   1515
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   1
         Left            =   2460
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   42
         Top             =   1140
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   1
         ItemData        =   "frmTriggerProp.frx":00C1
         Left            =   900
         List            =   "frmTriggerProp.frx":00C3
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   41
         Top             =   1140
         Visible         =   0   'False
         Width           =   1515
      End
      Begin VB.ComboBox cmbOp 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   0
         ItemData        =   "frmTriggerProp.frx":00C5
         Left            =   180
         List            =   "frmTriggerProp.frx":00CC
         Style           =   2  'Dropdown List
         TabIndex        =   40
         Top             =   1140
         Visible         =   0   'False
         Width           =   675
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   0
         ItemData        =   "frmTriggerProp.frx":00D6
         Left            =   900
         List            =   "frmTriggerProp.frx":00D8
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   39
         Top             =   720
         Visible         =   0   'False
         Width           =   1515
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   0
         Left            =   2460
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   38
         Top             =   720
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.ComboBox cmbEach 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   0
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   49
         Top             =   720
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.ComboBox cmbEach 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   1
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   50
         Top             =   1140
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.ComboBox cmbEach 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   2
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   51
         Top             =   1560
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.TextBox txtText 
         Height          =   315
         Index           =   0
         Left            =   180
         TabIndex        =   52
         Text            =   "Text1"
         Top             =   720
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.TextBox txtText 
         Height          =   735
         Index           =   1
         Left            =   180
         MultiLine       =   -1  'True
         TabIndex        =   53
         Text            =   "frmTriggerProp.frx":00DA
         Top             =   1140
         Visible         =   0   'False
         Width           =   4515
      End
      Begin VB.CommandButton btnBrowse 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Browse..."
         Height          =   315
         Left            =   2460
         TabIndex        =   54
         Top             =   720
         Visible         =   0   'False
         Width           =   1095
      End
      Begin VB.ComboBox cmbEach 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   3
         Left            =   180
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   58
         Top             =   1980
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.TextBox txtText 
         Height          =   315
         Index           =   2
         Left            =   900
         TabIndex        =   59
         Text            =   "Text1"
         Top             =   1140
         Visible         =   0   'False
         Width           =   3795
      End
      Begin VB.CheckBox chkOption 
         Caption         =   "Option"
         Height          =   315
         Left            =   2460
         TabIndex        =   60
         Top             =   1980
         Visible         =   0   'False
         Width           =   2235
      End
      Begin VB.CommandButton btnTest 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Test"
         Height          =   315
         Left            =   3600
         TabIndex        =   61
         Top             =   720
         Visible         =   0   'False
         Width           =   1095
      End
   End
   Begin VB.CommandButton btnPaste 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Paste"
      Height          =   315
      Left            =   9780
      TabIndex        =   36
      Top             =   2520
      Width           =   1095
   End
   Begin VB.CommandButton btnCopy 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Copy"
      Height          =   315
      Left            =   9780
      TabIndex        =   35
      Top             =   2100
      Width           =   1095
   End
   Begin VB.CommandButton btnCut 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cut"
      Height          =   315
      Left            =   9780
      TabIndex        =   34
      Top             =   1680
      Width           =   1095
   End
   Begin VB.CommandButton btnNew 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "New..."
      Height          =   315
      Left            =   9780
      TabIndex        =   33
      Top             =   600
      Width           =   1095
   End
   Begin VB.Frame fraDescription 
      Caption         =   "Description"
      Height          =   3195
      Left            =   60
      TabIndex        =   4
      Top             =   60
      Width           =   4815
      Begin VB.Frame fraStyle 
         Caption         =   "Class"
         Height          =   2160
         Left            =   2580
         TabIndex        =   19
         Top             =   900
         Width           =   2115
         Begin VB.CheckBox chkStyle 
            Caption         =   "Dreamer"
            Height          =   195
            Index           =   14
            Left            =   1065
            TabIndex        =   31
            Top             =   1815
            Width           =   900
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Lust"
            Height          =   195
            Index           =   13
            Left            =   1065
            TabIndex        =   30
            Top             =   1515
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Greed"
            Height          =   195
            Index           =   12
            Left            =   1065
            TabIndex        =   29
            Top             =   1215
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Pride"
            Height          =   195
            Index           =   11
            Left            =   1080
            TabIndex        =   28
            Top             =   300
            Width           =   735
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Wrath"
            Height          =   195
            Index           =   10
            Left            =   1080
            TabIndex        =   27
            Top             =   900
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Revelry"
            Height          =   195
            Index           =   9
            Left            =   1080
            TabIndex        =   26
            Top             =   600
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Lunacy"
            Height          =   195
            Index           =   8
            Left            =   120
            TabIndex        =   25
            Top             =   1800
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Magic"
            Height          =   195
            Index           =   6
            Left            =   120
            TabIndex        =   24
            Top             =   1500
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Fear"
            Height          =   195
            Index           =   5
            Left            =   120
            TabIndex        =   23
            Top             =   1200
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Evil"
            Height          =   195
            Index           =   4
            Left            =   105
            TabIndex        =   22
            Top             =   900
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Poison"
            Height          =   195
            Index           =   3
            Left            =   105
            TabIndex        =   21
            Top             =   600
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Curse"
            Height          =   195
            Index           =   2
            Left            =   105
            TabIndex        =   20
            Top             =   300
            Width           =   855
         End
      End
      Begin VB.CheckBox chkStyle 
         Caption         =   "Is a Trap?"
         Height          =   195
         Index           =   1
         Left            =   1470
         TabIndex        =   12
         Top             =   900
         Width           =   1035
      End
      Begin VB.CheckBox chkStyle 
         Caption         =   "Is a Skill?"
         Height          =   195
         Index           =   0
         Left            =   1470
         TabIndex        =   11
         Top             =   240
         Width           =   1005
      End
      Begin VB.TextBox txtName 
         Height          =   285
         Left            =   120
         MultiLine       =   -1  'True
         TabIndex        =   10
         Text            =   "frmTriggerProp.frx":00E0
         Top             =   1140
         Width           =   2355
      End
      Begin VB.ComboBox cmbTriggerType 
         Height          =   315
         Left            =   120
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   9
         Top             =   480
         Width           =   2355
      End
      Begin VB.TextBox txtComments 
         Height          =   1275
         Left            =   120
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   8
         Text            =   "frmTriggerProp.frx":00E6
         Top             =   1740
         Width           =   2355
      End
      Begin VB.ComboBox cmbLasting 
         Height          =   315
         Left            =   2580
         Style           =   2  'Dropdown List
         TabIndex        =   7
         Top             =   480
         Width           =   1155
      End
      Begin VB.TextBox txtSkillPoints 
         Height          =   285
         Left            =   3180
         MaxLength       =   5
         TabIndex        =   6
         Text            =   "99999"
         Top             =   495
         Visible         =   0   'False
         Width           =   555
      End
      Begin VB.TextBox txtTurns 
         Enabled         =   0   'False
         Height          =   285
         Left            =   3795
         MaxLength       =   3
         TabIndex        =   5
         Text            =   "255"
         Top             =   495
         Width           =   375
      End
      Begin VB.Label Label1 
         Caption         =   "Name"
         Height          =   195
         Index           =   7
         Left            =   120
         TabIndex        =   18
         Top             =   900
         Width           =   1215
      End
      Begin VB.Label Label2 
         Caption         =   "Event Timing"
         Height          =   195
         Left            =   120
         TabIndex        =   17
         Top             =   240
         Width           =   1335
      End
      Begin VB.Label Label1 
         Caption         =   "Comments"
         Height          =   195
         Index           =   0
         Left            =   120
         TabIndex        =   16
         Top             =   1500
         Width           =   1215
      End
      Begin VB.Label lblTurns 
         Caption         =   "Turns"
         Enabled         =   0   'False
         Height          =   195
         Left            =   4260
         TabIndex        =   15
         Top             =   540
         Width           =   435
      End
      Begin VB.Label lblSkillPoints 
         Caption         =   "SkillPts"
         Height          =   195
         Left            =   2580
         TabIndex        =   14
         Top             =   540
         Visible         =   0   'False
         Width           =   555
      End
      Begin VB.Label lblDuration 
         Caption         =   "Duration"
         Height          =   195
         Left            =   2580
         TabIndex        =   13
         Top             =   240
         Width           =   1215
      End
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Cancel          =   -1  'True
      Caption         =   "Cancel"
      Height          =   315
      Left            =   8700
      TabIndex        =   3
      Top             =   5820
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   7500
      TabIndex        =   2
      Top             =   5820
      Width           =   1095
   End
   Begin VB.CommandButton btnApply 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Apply"
      Enabled         =   0   'False
      Height          =   315
      Left            =   9900
      TabIndex        =   1
      Top             =   5820
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabTrigger 
      Height          =   5595
      Left            =   4980
      TabIndex        =   0
      Top             =   120
      Width           =   6015
      _ExtentX        =   10610
      _ExtentY        =   9869
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   4
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Statements"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Creatures"
            Key             =   ""
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Items"
            Key             =   ""
            Object.Tag             =   "3"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab4 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Triggers"
            Key             =   ""
            Object.Tag             =   "4"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
   Begin MSComDlg.CommonDialog dlgFile 
      Left            =   60
      Top             =   5760
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
End
Attribute VB_Name = "frmTriggerProp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim TriggerX As Trigger
Dim StatementX As New Statement
Dim Dirty As Integer
Dim AutoShow As Integer

Const bdStatements = 1
Const bdCreatures = 2
Const bdItems = 3
Const bdTriggers = 4

Public Sub ShowTrigger(InTree As TreeView, InTrig As Trigger, TrigType As Integer)
    Dim c As Integer
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set TriggerX = InTrig
    Select Case TrigType
        Case bdTrigTome
            Me.Caption = "Tome Trigger [" & TriggerX.Name & "]"
        Case bdTrigTopic
            Me.Caption = "Topic Trigger [" & TriggerX.Name & "]"
        Case bdTrigEncounter
            Me.Caption = "Encounter Trigger [" & TriggerX.Name & "]"
        Case bdTrigItem
            Me.Caption = "Item Trigger [" & TriggerX.Name & "]"
        Case bdTrigCreature
            Me.Caption = "Creature Trigger [" & TriggerX.Name & "]"
        Case bdTrigTrig
            Me.Caption = "Sub-Trigger [" & TriggerX.Name & "]"
        Case bdTrigTheme
            Me.Caption = "Theme Trigger [" & TriggerX.Name & "]"
    End Select
    ' Setup TriggerNames
    modDM.BuildTriggerList cmbTriggerType, TrigType
    ' Show Trigger information
    cmbTriggerType.ListIndex = 0
    For c = 0 To cmbTriggerType.ListCount - 1
        If TriggerX.TriggerType = cmbTriggerType.ItemData(c) Then
            cmbTriggerType.ListIndex = c
            Exit For
        End If
    Next c
    txtName.Text = TriggerX.Name
    txtComments.Text = TriggerX.Comments
    txtSkillPoints.Text = Format(TriggerX.SkillPoints)
    If TriggerX.Style(7) = True Then
        txtTurns.Text = Format(TriggerX.Turns)
        cmbLasting.ListIndex = 2
    ElseIf TriggerX.Style(0) = True Then
        txtTurns.Text = Format(TriggerX.Turns)
    Else
        Select Case TriggerX.Turns
            Case 0  ' Infinite
                cmbLasting.ListIndex = 3
            Case 1  ' One Time
                cmbLasting.ListIndex = 0
            Case Else   ' Charges
                txtTurns.Text = Format(TriggerX.Turns)
                cmbLasting.ListIndex = 1
        End Select
    End If
    cmbLasting_Click
    For c = 0 To 6
        chkStyle(c).Value = TriggerX.Style(c) * CInt(True)
    Next c
    For c = 8 To 14
        chkStyle(c).Value = TriggerX.Style(c) * CInt(True)
    Next c
    ListStatements
    txtStatements.SelStart = 0
    FindStatement True, True
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Function UpdateTrigger() As Integer
    Dim c As Integer, StartPos As Integer, EndPos As Integer, ErrorMsg As String, TriggerZ As New Trigger
    Screen.MousePointer = 11
    ' Before anything else, attempt a full parse on the Statements
    c = 1: StartPos = 1: ErrorMsg = ""
    Do Until c > Len(txtStatements.Text)
        If Mid(txtStatements.Text, c, 2) = Chr(13) & Chr(10) Or c = Len(txtStatements.Text) Then
            If c = Len(txtStatements.Text) Then
                EndPos = c + 1
            Else
                EndPos = c
            End If
            ' Parse the Statement
            If EndPos - StartPos > 0 Then
                Set StatementX = TriggerZ.AddStatement
                ErrorMsg = ParseStatement(frmMDI.Tome, frmMDI.Area, TriggerX, StatementX, _
                    Mid(txtStatements.Text, StartPos, EndPos - StartPos))
                If ErrorMsg <> "" Then
                    ' Display Error Message
                    MsgBox ErrorMsg, vbExclamation
                    txtStatements.SelStart = StartPos - 1
                    txtStatements.SelLength = EndPos - StartPos
                    txtStatements.SetFocus
                    ShowStatement
                    UpdateTrigger = False
                    Screen.MousePointer = 0
                    Exit Function
                End If
            End If
            c = EndPos + 2
            StartPos = c
        Else
            c = c + 1
        End If
    Loop
    ' Copy parses Statements to TriggerX
    Set TriggerX.Statements = TriggerZ.Statements
    ' Now update Trigger
    TriggerX.TriggerType = cmbTriggerType.ItemData(cmbTriggerType.ListIndex)
    TriggerX.Name = txtName.Text
    TriggerX.Comments = txtComments.Text
    TriggerX.SkillPoints = CInt(txtSkillPoints.Text)
    For c = 0 To 6
        TriggerX.Style(c) = chkStyle(c).Value * CInt(True)
    Next c
    Select Case cmbLasting.ListIndex
        Case 0  ' One Time
            TriggerX.Style(7) = False
            TriggerX.Turns = 1
        Case 1  ' Charges
            TriggerX.Style(7) = False
            TriggerX.Turns = CByte(txtTurns.Text)
        Case 2  ' Turns
            TriggerX.Style(7) = True
            TriggerX.Turns = CByte(txtTurns.Text)
        Case 3  ' Infinite
            TriggerX.Style(7) = False
            TriggerX.Turns = 0
    End Select
    If chkStyle(0).Value > 0 Then
        TriggerX.Turns = CByte(txtTurns.Text)
    End If
    For c = 8 To 14
        TriggerX.Style(c) = chkStyle(c).Value * CInt(True)
    Next c
    ' Update ProjectList
    TreeViewX.Nodes(Me.Tag).Text = TriggerName(TriggerX.TriggerType) & " " & TriggerX.Name
    SetDirty False
    UpdateTrigger = True
    Screen.MousePointer = 0
End Function

Private Sub InitGame()
    Dim c As Integer, i As Integer
    ' Load and Setup Statement names
    For c = 1 To bdStatementCount
        If Syntax(c, 0) <> "" Then
            If Syntax(c, 0) = "'" Then
                cmbStatement.AddItem "TriggerComment"
            Else
                cmbStatement.AddItem Syntax(c, 0)
            End If
            cmbStatement.ItemData(cmbStatement.NewIndex) = c
        End If
    Next c
    ' Set to now update StatementX in Combat Boxes
    AutoShow = False
    ' Setup Lasting (One Time, Charges, Turns)
    cmbLasting.AddItem "One Time"
    cmbLasting.AddItem "Charges"
    cmbLasting.AddItem "Turns"
    cmbLasting.AddItem "Infinite"
    ' Populate Op combo boxes in StatementEditor
    For c = 0 To 1
        cmbOp(c).Clear
        For i = 0 To 13
            cmbOp(c).AddItem OpToText(i)
            cmbOp(c).ItemData(cmbOp(c).NewIndex) = i
        Next i
    Next c
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Private Function GetFileName(FileType As String, FileDefault As String) As String
    On Error Resume Next
    dlgFile.CancelError = True
    dlgFile.Filter = FileType & "|All Files (*.*)|*.*"
    dlgFile.FilterIndex = 1
    dlgFile.Flags = cdlOFNFileMustExist Or cdlOFNHideReadOnly Or cdlOFNNoChangeDir
    dlgFile.FileName = FileDefault
    dlgFile.ShowOpen
    If Err.Number = cdlCancel Then
        Exit Function
    End If
    ' Return file name
    GetFileName = dlgFile.FileTitle
End Function

Private Function FindStatement(Show As Integer, Update As Integer) As Integer
    Dim ErrStart As Long, ErrLength As Long
    Dim StartPos As Long, EndPos As Long, ErrorMsg As String
    Dim Text As String
    FindStatement = 0
    Dim c As Long, i As Long
    ' Find start of a line
    StartPos = 0
    If txtStatements.SelStart < 2 Then
        ' Start of the first line
        StartPos = 1
    ElseIf Mid(txtStatements.Text, txtStatements.SelStart - 1, 2) = Chr(13) & Chr(10) Then
        ' Start of a line other than first
        StartPos = txtStatements.SelStart + 1
    Else
        ' Midpoint of a line
        For c = txtStatements.SelStart To 2 Step -1
            If Mid(txtStatements.Text, c - 1, 2) = Chr(13) & Chr(10) Then
                StartPos = c + 1
                Exit For
            End If
        Next c
        ' Midpoint of the first line
        If StartPos = 0 Then
            StartPos = 1
        End If
    End If
    ' Find end of the line
    EndPos = 0
    For c = StartPos To Len(txtStatements.Text) - 1
        If Mid(txtStatements.Text, c, 2) = Chr(13) & Chr(10) Then
            EndPos = c - 1
            Exit For
        End If
    Next c
    ' End of the last line
    If EndPos = 0 Then
        EndPos = Len(txtStatements.Text)
    End If
    ' Parse the Statement
    ErrorMsg = ""
    If Update = True Then
        Set StatementX = New Statement
        ErrorMsg = ParseStatement(frmMDI.Tome, frmMDI.Area, TriggerX, StatementX, _
            Mid(txtStatements.Text, StartPos, EndPos - StartPos + 1))
    End If
    If ErrorMsg <> "" And Show = False Then
        ' Display Error Message
        MsgBox ErrorMsg, vbExclamation
        FindStatement = -1
    ElseIf ErrorMsg = "" Then
        ' Redisplay parsed Statement
        modBD.StatementToText frmMDI.Tome, frmMDI.Area, TriggerX, StatementX, Text
        If Mid(txtStatements.Text, StartPos, EndPos - StartPos + 1) <> Text Then
            txtStatements.SelStart = StartPos - 1
            txtStatements.SelLength = EndPos - StartPos + 1
            txtStatements.SelText = Text
        End If
    End If
    ' Might just show the statement
    If Show = True Then
        ShowStatement
    End If
End Function

Private Sub ShowStatement()
    Dim c As Integer, i As Integer, k As Integer, j As Integer, w As Integer, Index As Integer
    ' In this context, w represents the available portion of a line for display.
    ' Each cmbEach represents 1/2 a line. Each cmbContext/Var represent a full line.
    ' The control's tag represents the byte location (SyntaxIndex) in the Statement.
    AutoShow = True
    For c = 0 To 3
        cmbContext(c).Visible = False: cmbVar(c).Visible = False
    Next c
    For c = 0 To 3
        cmbEach(c).Visible = False
    Next c
    For c = 0 To 1
        cmbOp(c).Visible = False
    Next c
    For c = 0 To 2
        txtText(c).Visible = False
    Next c
    btnBrowse.Visible = False
    btnTest.Visible = False
    chkOption.Visible = False
    ' If a blank statement, the shut everything off
    If StatementX.Statement = 0 Then
        cmbStatement.Visible = False
        Exit Sub
    End If
    cmbStatement.Visible = True
    For c = 0 To cmbStatement.ListCount - 1
        If StatementX.Statement = cmbStatement.ItemData(c) Then
            cmbStatement.ListIndex = c
            Exit For
        End If
    Next c
    ' Show appropriate stuff
    w = 0
    For c = 1 To SyntaxIndex(StatementX.Statement, 0)
        DoEvents
        Index = SyntaxIndex(StatementX.Statement, c)
        Select Case Syntax(StatementX.Statement, c)
            Case "Var", "(Var)"
                For j = 0 To Abs(Syntax(StatementX.Statement, c) = "(Var)")
                    i = Int((w + 1) / 2)
                    cmbContext(i).Clear
                    For k = 0 To bdContextCount
                        cmbContext(i).AddItem ContextToText(k)
                        cmbContext(i).ItemData(cmbContext(i).NewIndex) = k
                    Next k
                    For k = 0 To cmbContext(i).ListCount - 1
                        If cmbContext(i).ItemData(k) = StatementX.B(Index) Then
                            cmbContext(i).ListIndex = k
                            cmbContext(i).Tag = Index
                            Exit For
                        End If
                    Next k
                    cmbVar(i).Clear
                    For k = 0 To 255
                        If VarToText(StatementX.B(Index), k) = "" Then
                            Exit For
                        End If
                        If VarToText(StatementX.B(Index), k) <> "<Reserved>" Then
                            ' Format Pos, Neg and Random numbers to they list in order
                            Select Case StatementX.B(Index)
                                Case 29, 30, 32
                                    cmbVar(i).AddItem Format(VarToText(StatementX.B(Index), k), "000")
                                Case Else
                                    cmbVar(i).AddItem VarToText(StatementX.B(Index), k)
                            End Select
                            cmbVar(i).ItemData(cmbVar(i).NewIndex) = k
                        End If
                    Next k
                    For k = 0 To cmbVar(i).ListCount - 1
                        If cmbVar(i).ItemData(k) = StatementX.B(Index + 1) Then
                            cmbVar(i).ListIndex = k
                            cmbVar(i).Tag = Index + 1
                            Exit For
                        End If
                    Next k
                    cmbContext(i).Visible = True
                    cmbVar(i).Visible = True
                    w = w + 2
                    Index = Index + 3
                Next j
            Case "Op"
                i = Abs(w > 2)
                For k = 0 To 13
                    If cmbOp(i).ItemData(k) = StatementX.B(Index) Then
                        cmbOp(i).ListIndex = k
                        cmbOp(i).Tag = Index
                        Exit For
                    End If
                Next k
                cmbOp(i).Visible = True
            Case "Text1", "Text3"
                txtText(0).Visible = True
                txtText(0).Text = BreakText(StatementX.Text, Index + 1)
                txtText(0).Tag = Index
                w = w + 1
                If Syntax(StatementX.Statement, c) = "Text3" Then
                    btnBrowse.Visible = True
                    Select Case StatementX.Statement
                        Case 33 'PlaySound
                            btnTest.Visible = True
                        Case 34 'PlayMusic
                            btnTest.Visible = True
                        Case 41 'CutScene
                        Case 46 'PlaySFX
                        Case 69 'PlayVideo
                    End Select
                    w = w + 1
                End If
            Case "Text2", "Spec"
                txtText(1).Visible = True
                txtText(1).Text = BreakText(StatementX.Text, Index + 1)
                txtText(1).Tag = Index
                w = 5
            Case "Text4"
                txtText(2).Visible = True
                txtText(2).Text = BreakText(StatementX.Text, Index + 1)
                txtText(2).Tag = Index
                w = 3
            Case "List1", "List2", "List3", "List4"
                StatementToList frmMDI.Tome, frmMDI.Area, TriggerX, StatementX, ListIndex(), List()
                i = Int(w / 2): j = Right(Syntax(StatementX.Statement, c), 1) - 1
                If w Mod 2 = 0 Then
                    cmbEach(i).Clear: cmbEach(i).Tag = Index
                    For k = 0 To ListIndex(j)
                        If List(j, k) <> "" Then
                            cmbEach(i).AddItem List(j, k)
                            cmbEach(i).ItemData(cmbEach(i).NewIndex) = k
                        End If
                    Next k
                    For k = 0 To cmbEach(i).ListCount - 1
                        If cmbEach(i).ItemData(k) = StatementX.B(Index) Then
                            cmbEach(i).ListIndex = k
                            
                            Exit For
                        End If
                    Next k
                    cmbEach(i).Visible = True
                Else
                    cmbVar(i).Clear: cmbVar(i).Tag = Index
                    For k = 0 To ListIndex(j)
                        If List(j, k) <> "" Then
                            cmbVar(i).AddItem List(j, k)
                            cmbVar(i).ItemData(cmbVar(i).NewIndex) = k
                        End If
                    Next k
                    For k = 0 To cmbVar(i).ListCount - 1
                        If cmbVar(i).ItemData(k) = StatementX.B(Index) Then
                            cmbVar(i).ListIndex = k
                            Exit For
                        End If
                    Next k
                    cmbVar(i).Visible = True
                End If
                w = w + 1
            Case "(List)"
                StatementToList frmMDI.Tome, frmMDI.Area, TriggerX, StatementX, ListIndex(), List()
                For k = 0 To 2
                    cmbEach(k).Visible = True: cmbEach(k).Clear: cmbEach(k).Tag = k * 2
                    cmbVar(k).Visible = True: cmbVar(k).Clear: cmbVar(k).Tag = k * 2 + 1
                    For j = 0 To 20
                        cmbEach(k).AddItem List(0, j)
                        cmbEach(k).ItemData(cmbEach(k).NewIndex) = j
                        cmbVar(k).AddItem List(0, j)
                        cmbVar(k).ItemData(cmbVar(k).NewIndex) = j
                    Next j
                    For j = 0 To cmbEach(k).ListCount - 1
                        If cmbEach(k).ItemData(j) = StatementX.B(k * 2) Then
                            cmbEach(k).ListIndex = j
                        End If
                    Next j
                    For j = 0 To cmbVar(k).ListCount - 1
                        If cmbVar(k).ItemData(j) = StatementX.B(k * 2 + 1) Then
                            cmbVar(k).ListIndex = j
                        End If
                    Next j
                Next k
                w = 6
        End Select
    Next c
    ' Show additional check box if necessary
    If c + 1 < 8 Then
        If Syntax(StatementX.Statement, c) <> "" Then
            Index = SyntaxIndex(StatementX.Statement, c)
            chkOption.Caption = Syntax(StatementX.Statement, c)
            chkOption.Value = Abs(StatementX.B(Index) > 0)
            chkOption.Tag = Index
            chkOption.Visible = True
        End If
    End If
    AutoShow = False
End Sub

Private Sub UpdateStatement()
    Dim c As Integer, Found As Integer
    Set StatementX = New Statement
    StatementX.Statement = cmbStatement.ItemData(cmbStatement.ListIndex)
    For c = 0 To 3
        If cmbContext(c).Visible = True Then
            StatementX.B(cmbContext(c).Tag) = cmbContext(c).ItemData(cmbContext(c).ListIndex)
        End If
        If cmbVar(c).Visible = True And cmbVar(c).ListIndex > -1 Then
            StatementX.B(cmbVar(c).Tag) = cmbVar(c).ItemData(cmbVar(c).ListIndex)
        End If
    Next c
    For c = 0 To 3
        If cmbEach(c).Visible = True And cmbEach(c).ListIndex > -1 Then
            StatementX.B(cmbEach(c).Tag) = cmbEach(c).ItemData(cmbEach(c).ListIndex)
        End If
    Next c
    For c = 0 To 1
        If cmbOp(c).Visible = True Then
            StatementX.B(cmbOp(c).Tag) = cmbOp(c).ItemData(cmbOp(c).ListIndex)
        End If
    Next c
    For c = 0 To 2
        If txtText(c).Visible = True Then
            Select Case txtText(c).Tag
                Case 0
                    If Len(StatementX.Text) > 0 Then
                        StatementX.Text = txtText(c).Text & StatementX.Text
                    Else
                        StatementX.Text = txtText(c).Text
                    End If
                Case 1
                    StatementX.Text = StatementX.Text & "|" & txtText(c).Text
            End Select
        End If
    Next c
    If chkOption.Visible = True Then
        StatementX.B(chkOption.Tag) = chkOption.Value
    End If
    FindStatement False, False
    ' If at end of text then add a return
    Found = False
    For c = txtStatements.SelStart To Len(txtStatements.Text)
        If Mid(txtStatements.Text, c, 2) = Chr(13) & Chr(10) Then
            Found = True
            Exit For
        End If
    Next c
    If Found = False Then
        txtStatements.Text = txtStatements.Text & Chr(13) & Chr(10)
        txtStatements.SelStart = Len(txtStatements.Text)
    End If
'    FindStatement False, True
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTrigger.SelectedItem.Tag
            Case bdStatements
            Case bdTriggers
                frmMDI.EditProperties Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditProperties Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditProperties Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub CutThing()
    If tabTrigger.SelectedItem.Tag = bdStatements Then
        CopyThing
        txtStatements.SelText = ""
    Else
        If lstThings.ListIndex > -1 Then
            Select Case tabTrigger.SelectedItem.Tag
                Case bdStatements
                Case bdTriggers
                    frmMDI.EditCut Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
                Case bdCreatures
                    frmMDI.EditCut Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
                Case bdItems
                    frmMDI.EditCut Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
            End Select
        End If
    End If
End Sub

Private Sub CopyThing()
    If tabTrigger.SelectedItem.Tag = bdStatements Then
        Clipboard.Clear
        Clipboard.SetText Mid(txtStatements.Text, txtStatements.SelStart + 1, txtStatements.SelLength)
    Else
        If lstThings.ListIndex > -1 Then
            Select Case tabTrigger.SelectedItem.Tag
                Case bdStatements
                Case bdTriggers
                    frmMDI.EditCopy Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
                Case bdCreatures
                    frmMDI.EditCopy Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
                Case bdItems
                    frmMDI.EditCopy Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
            End Select
        End If
    End If
End Sub

Private Sub PasteThing()
    Dim Text As String
    If tabTrigger.SelectedItem.Tag = bdStatements Then
        Text = Clipboard.GetText(vbCFText)
        txtStatements.SelText = Text
    Else
        Select Case tabTrigger.SelectedItem.Tag
            Case bdStatements
            Case bdTriggers
                If frmMDI.BufferType = bdEditTrigger Then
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
        End Select
    End If
End Sub

Private Sub NewThing()
    Dim c As Integer
    Select Case tabTrigger.SelectedItem.Tag
        Case bdStatements
            If Len(txtStatements.Text) > 0 Then
                For c = txtStatements.SelStart + 1 To Len(txtStatements.Text)
                    If Mid(txtStatements.Text, c, 2) = Chr(13) & Chr(10) Then
                        txtStatements.SelStart = c - 1
                        txtStatements.SelText = Chr(13) & Chr(10)
                        FindStatement True, True
                        Exit For
                    End If
                Next
                If c > Len(txtStatements.Text) Then
                    txtStatements.Text = txtStatements.Text & Chr(13) & Chr(10)
                End If
            End If
        Case bdTriggers
            frmMDI.EditAdd Me.Tag, bdEditTrigger
        Case bdCreatures
            frmMDI.EditAdd Me.Tag, bdEditCreature
        Case bdItems
            frmMDI.EditAdd Me.Tag, bdEditItem
    End Select
End Sub

Public Sub ListStatements()
    Dim StmtX As Statement, Text As String
    ' Show Statement Text
    Screen.MousePointer = 11
    btnEdit.Visible = False
    txtStatements.Text = ""
    For Each StmtX In TriggerX.Statements
        modBD.StatementToText frmMDI.Tome, frmMDI.Area, TriggerX, StmtX, Text
        txtStatements.Text = txtStatements.Text & Text & Chr(13) & Chr(10)
    Next StmtX
    Screen.MousePointer = 0
End Sub

Public Sub ListCreatures()
    Dim c As Integer
    Screen.MousePointer = 11
    btnEdit.Visible = True
    lstThings.Clear
    For c = 1 To TriggerX.Creatures.Count
        lstThings.AddItem TriggerX.Creatures(c).Name
        lstThings.ItemData(lstThings.NewIndex) = TriggerX.Creatures(c).Index
    Next c
    Screen.MousePointer = 0
End Sub

Public Sub ListItems()
    Dim c As Integer
    Screen.MousePointer = 11
    btnEdit.Visible = True
    lstThings.Clear
    For c = 1 To TriggerX.Items.Count
        lstThings.AddItem TriggerX.Items(c).Name
        lstThings.ItemData(lstThings.NewIndex) = TriggerX.Items(c).Index
    Next c
    Screen.MousePointer = 0
End Sub

Public Sub ListTriggers()
    Dim c As Integer
    Screen.MousePointer = 11
    btnEdit.Visible = True
    lstThings.Clear
    For c = 1 To TriggerX.Triggers.Count
        lstThings.AddItem TriggerName(TriggerX.Triggers(c).TriggerType) & " " & TriggerX.Triggers(c).Name
        lstThings.ItemData(lstThings.NewIndex) = TriggerX.Triggers(c).Index
    Next c
    Screen.MousePointer = 0
End Sub

Private Sub btnApply_Click()
    UpdateTrigger
End Sub

Private Sub btnBrowse_Click()
    If cmbStatement.ListIndex > -1 Then
        Select Case cmbStatement.ItemData(cmbStatement.ListIndex)
            Case 33 'PlaySound
                txtText(0).Text = GetFileName("Wave Files (*.wav)|*.wav", App.Path & "\Data\Sounds\*.wav")
            Case 34 'PlayMusic
                txtText(0).Text = GetFileName("MIDI Files (*.mid)|*.mid|MP3 Files (*.mp3)|*.mp3", App.Path & "\Data\Music\*.mid")
            Case 41 'CutScene
                txtText(0).Text = GetFileName("Picture Files (*.bmp)|*.bmp", App.Path & "\Data\*.bmp")
            Case 46, 72, 73 'PlaySFX, CombatAnimation, MapAnimation
                txtText(0).Text = GetFileName("SFX Files (*.bmp)|*.bmp", App.Path & "\Data\Graphics\Effects\*.bmp")
            Case 69 'PlayVideo
                txtText(0).Text = GetFileName("AVI Files (*.avi)|*.avi|MPEG Files (*.mpg)|*.mpg", App.Path & "\Data\Video\*.avi")
        End Select
        SetDirty True
    End If
End Sub

Private Sub btnCancel_Click()
    Unload Me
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

Private Sub btnNew_Click()
    NewThing
End Sub

Private Sub btnOk_Click()
    If UpdateTrigger = True Then
        Unload Me
    End If
End Sub

Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub btnTest_Click()
    If cmbStatement.ListIndex > -1 Then
        Screen.MousePointer = 11
        Select Case cmbStatement.ItemData(cmbStatement.ListIndex)
            Case 33 'PlaySound
                modDM.PlaySound LCase(txtText(0).Text), (chkOption.Value > 0)
            Case 34 'PlayMusic
                modDM.PlayMusic txtText(0).Text, frmMDI.Tome.LoadPath
            Case 41 'CutScene
            Case 46 'PlaySFX
            Case 69 'PlayVideo
        End Select
        SetDirty True
        Screen.MousePointer = 0
    End If
End Sub

Private Sub btnUpdate_Click()
    UpdateStatement
End Sub

Private Sub chkStyle_Click(Index As Integer)
    Dim c As Integer
    If Index = 0 Then ' If checked Skill
        If chkStyle(0).Value = 1 Then
            For c = 1 To 6
                chkStyle(c).Enabled = False
            Next c
            cmbLasting.Visible = False
            lblTurns.Caption = "Cost"
            lblTurns.Enabled = True
            lblTurns.Visible = True
            txtTurns.Enabled = True
            txtTurns.Visible = True
            lblSkillPoints.Visible = True
            txtSkillPoints.Visible = True
            lblDuration.Caption = ""
        Else
            For c = 1 To 6
                chkStyle(c).Enabled = True
            Next c
            cmbLasting.Visible = True
            lblSkillPoints.Visible = False
            txtSkillPoints.Visible = False
            lblDuration.Caption = "Duration"
            cmbLasting_Click
        End If
    End If
    SetDirty True
End Sub

Private Sub cmbContext_Click(Index As Integer)
    Dim c As Integer, k As Integer
    If cmbContext(Index).ListIndex > -1 And AutoShow = False Then
        k = cmbContext(Index).ItemData(cmbContext(Index).ListIndex)
        cmbVar(Index).Clear
        For c = 0 To 255
            If VarToText(k, c) = "" Then
                Exit For
            End If
            If VarToText(k, c) <> "<Reserved>" Then
                ' This format Pos, Neg and Random numbers to they list in order
                Select Case k
                    Case 29, 30, 32
                        cmbVar(Index).AddItem Format(VarToText(k, c), "000")
                    Case Else
                        cmbVar(Index).AddItem VarToText(k, c)
                End Select
                cmbVar(Index).ItemData(cmbVar(Index).NewIndex) = c
                cmbVar(Index).ListIndex = 0
            End If
        Next c
    End If
End Sub

Private Sub cmbEach_Click(Index As Integer)
    Dim c As Integer
    If cmbEach(Index).ListIndex > -1 And Index = 0 And AutoShow = False Then
        Select Case StatementX.Statement
            Case 9, 13, 26, 70 ' ForEach, Set, Destroy, Find
                StatementX.B(cmbEach(Index).Tag) = cmbEach(Index).ItemData(cmbEach(Index).ListIndex)
                StatementToList frmMDI.Tome, frmMDI.Area, TriggerX, StatementX, ListIndex(), List()
                cmbVar(0).Clear
                For c = 0 To ListIndex(1)
                    If List(1, c) <> "" Then
                        cmbVar(0).AddItem List(1, c)
                        cmbVar(0).ItemData(cmbVar(0).NewIndex) = c
                    End If
                Next c
                cmbVar(0).ListIndex = 0
                For c = 0 To cmbVar(0).ListCount - 1
                    If cmbVar(0).ItemData(c) = StatementX.B(cmbVar(0).Tag) Then
                        cmbVar(0).ListIndex = c
                        Exit For
                    End If
                Next c
        End Select
    End If
End Sub

Private Sub cmbLasting_Click()
    Select Case cmbLasting.ListIndex
        Case 0  ' One Time
            txtTurns.Visible = False
            txtTurns.Text = "1"
            lblTurns.Visible = False
        Case 1  ' Charges
            txtTurns.Visible = True
            txtTurns.Enabled = True
            lblTurns.Visible = True
            lblTurns.Caption = "Charges"
            lblTurns.Enabled = True
        Case 2  ' Turns
            txtTurns.Visible = True
            txtTurns.Enabled = True
            lblTurns.Visible = True
            lblTurns.Caption = "Turns"
            lblTurns.Enabled = True
        Case 3  ' Infinite
            txtTurns.Visible = False
            txtTurns.Text = "0"
            lblTurns.Visible = False
    End Select
    SetDirty True
End Sub

Private Sub cmbStatement_Click()
    If cmbStatement.ListIndex > -1 And AutoShow = False Then
        StatementX.Statement = cmbStatement.ItemData(cmbStatement.ListIndex)
        ShowStatement
    End If
End Sub

Private Sub cmbTriggerType_Click()
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub tabTrigger_Click()
    Select Case tabTrigger.SelectedItem.Tag
        Case bdStatements
            txtStatements.Visible = True
            fraStatementEditor.Visible = True
            btnEdit.Visible = False
            lstThings.Visible = False
        Case bdCreatures
            txtStatements.Visible = False
            fraStatementEditor.Visible = False
            btnEdit.Visible = True
            lstThings.Visible = True
            ListCreatures
        Case bdItems
            txtStatements.Visible = False
            fraStatementEditor.Visible = False
            btnEdit.Visible = True
            lstThings.Visible = True
            ListItems
        Case bdTriggers
            txtStatements.Visible = False
            fraStatementEditor.Visible = False
            btnEdit.Visible = True
            lstThings.Visible = True
            ListTriggers
    End Select
End Sub

Private Sub txtComments_Change()
    SetDirty True
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub

Private Sub txtSkillPoints_Change()
    SetDirty True
End Sub

Private Sub txtStatements_Change()
    SetDirty True
End Sub

Private Sub txtStatements_KeyDown(KeyCode As Integer, Shift As Integer)
    If KeyCode = vbKeyReturn Then
        FindStatement False, True
    ElseIf (Shift And vbCtrlMask) > 0 Then
        Select Case KeyCode
            Case 88, 120    ' X-Cut
                CutThing
            Case 67, 99     ' C-Copy
                CopyThing
            Case 86, 118    ' V-Paste
                PasteThing
                Clipboard.Clear
        End Select
    End If
End Sub

Private Sub txtStatements_KeyUp(KeyCode As Integer, Shift As Integer)
    Select Case KeyCode
        Case vbKeyUp, vbKeyDown, vbKeyRight, vbKeyLeft, vbKeyPageUp, vbKeyPageDown
            FindStatement True, True
    End Select
End Sub

Private Sub txtStatements_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    FindStatement True, True
End Sub

Private Sub txtTurns_Change()
    SetDirty True
End Sub
