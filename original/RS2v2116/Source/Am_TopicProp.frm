VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmTopic 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Topic Properties"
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
   Begin VB.Frame fraTopic 
      BorderStyle     =   0  'None
      Height          =   3015
      Index           =   0
      Left            =   120
      TabIndex        =   4
      Top             =   420
      Width           =   5655
      Begin VB.Frame Frame1 
         Caption         =   "Details"
         Height          =   2895
         Left            =   60
         TabIndex        =   5
         Top             =   0
         Width           =   5535
         Begin VB.CheckBox chkDefault 
            Caption         =   "Lists by default?"
            Height          =   195
            Left            =   4020
            TabIndex        =   21
            Top             =   240
            Width           =   1455
         End
         Begin VB.TextBox txtSay 
            Height          =   315
            Left            =   120
            TabIndex        =   19
            Text            =   "Text2"
            Top             =   480
            Width           =   5295
         End
         Begin VB.ComboBox cmbActionRef 
            Height          =   315
            Left            =   2100
            Style           =   2  'Dropdown List
            TabIndex        =   18
            Top             =   2400
            Width           =   3315
         End
         Begin VB.ComboBox cmbAction 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   16
            Top             =   2400
            Width           =   1875
         End
         Begin VB.TextBox txtReply 
            Height          =   1035
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   6
            Text            =   "Am_TopicProp.frx":0000
            Top             =   1080
            Width           =   5295
         End
         Begin VB.Label Label1 
            Caption         =   "PC says"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   20
            Top             =   240
            Width           =   1215
         End
         Begin VB.Label Label1 
            Caption         =   "Action"
            Height          =   195
            Index           =   1
            Left            =   120
            TabIndex        =   17
            Top             =   2160
            Width           =   1575
         End
         Begin VB.Label Label1 
            Caption         =   "NPC Replies"
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   7
            Top             =   840
            Width           =   1215
         End
      End
   End
   Begin VB.Frame fraTopic 
      BorderStyle     =   0  'None
      Height          =   2955
      Index           =   1
      Left            =   120
      TabIndex        =   8
      Top             =   420
      Width           =   5655
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Height          =   315
         Left            =   4500
         TabIndex        =   15
         Top             =   1800
         Width           =   1095
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Height          =   315
         Left            =   4500
         TabIndex        =   14
         Top             =   1380
         Width           =   1095
      End
      Begin VB.CommandButton btnCut 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Cut"
         Height          =   315
         Left            =   4500
         TabIndex        =   12
         Top             =   780
         Width           =   1095
      End
      Begin VB.CommandButton btnInsert 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "New"
         Height          =   315
         Left            =   4500
         TabIndex        =   11
         Top             =   360
         Width           =   1095
      End
      Begin VB.CommandButton btnEdit 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Edit..."
         Height          =   315
         Left            =   4500
         TabIndex        =   10
         Top             =   2400
         Width           =   1095
      End
      Begin VB.ListBox lstThings 
         Height          =   2400
         Left            =   60
         TabIndex        =   9
         Top             =   360
         Width           =   4335
      End
      Begin VB.Label lblAttached 
         Caption         =   "Triggers Attached to Item"
         Height          =   195
         Left            =   60
         TabIndex        =   13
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
      TabIndex        =   3
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2340
      TabIndex        =   2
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
      TabIndex        =   1
      Top             =   3600
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabTopicProp 
      Height          =   3435
      Left            =   60
      TabIndex        =   0
      Top             =   60
      Width           =   5775
      _ExtentX        =   10186
      _ExtentY        =   6059
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   3
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Factoids"
            Key             =   ""
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Triggers"
            Key             =   ""
            Object.Tag             =   "3"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmTopic"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim CreatureX As Creature
Dim ConvoX As Conversation
Dim TopicX As Topic
Dim Dirty As Integer
Const bdGeneral = 1
Const bdFactoids = 2
Const bdTriggers = 3

Const bdActionDoNothing = 0
Const bdActionSetConvo = 1
Const bdActionRemove = 2
Const bdActionAdd = 3
Const bdActionReplace = 4
Const bdActionClose = 5

Private Sub SetActionRef(InAction As Integer)
    Dim c As Integer
    cmbActionRef.Clear
    cmbActionRef.Enabled = False
    Select Case InAction
        Case bdActionDoNothing
        Case bdActionSetConvo
            For c = 1 To CreatureX.Conversations.Count
                cmbActionRef.AddItem CreatureX.Conversations(c).Name
                cmbActionRef.ItemData(cmbActionRef.NewIndex) = CreatureX.Conversations(c).Index
            Next c
            If cmbActionRef.ListCount > 0 Then
                cmbActionRef.ListIndex = 0
                cmbActionRef.Enabled = True
            End If
        Case bdActionRemove
        Case bdActionAdd
            For c = 1 To ConvoX.Topics.Count
                cmbActionRef.AddItem ConvoX.Topics(c).Say
                cmbActionRef.ItemData(cmbActionRef.NewIndex) = ConvoX.Topics(c).Index
            Next c
        Case bdActionReplace
            For c = 1 To ConvoX.Topics.Count
                cmbActionRef.AddItem ConvoX.Topics(c).Say
                cmbActionRef.ItemData(cmbActionRef.NewIndex) = ConvoX.Topics(c).Index
            Next c
        Case bdActionClose
    End Select
    If cmbActionRef.ListCount > 0 Then
        cmbActionRef.ListIndex = 0
        cmbActionRef.Enabled = True
    End If
End Sub

Private Sub InitGame()
    cmbAction.AddItem "Do Nothing"
    cmbAction.ItemData(cmbAction.NewIndex) = bdActionDoNothing
    cmbAction.AddItem "Set CurrentConvo"
    cmbAction.ItemData(cmbAction.NewIndex) = bdActionSetConvo
    cmbAction.AddItem "Remove this Topic"
    cmbAction.ItemData(cmbAction.NewIndex) = bdActionRemove
    cmbAction.AddItem "Add a Topic"
    cmbAction.ItemData(cmbAction.NewIndex) = bdActionAdd
    cmbAction.AddItem "Replace this Topic"
    cmbAction.ItemData(cmbAction.NewIndex) = bdActionReplace
    cmbAction.AddItem "Close Conversation"
    cmbAction.ItemData(cmbAction.NewIndex) = bdActionClose
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTopicProp.SelectedItem.Tag
            Case bdFactoids
                frmMDI.EditProperties Me.Tag & "F" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTriggers
                frmMDI.EditProperties Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
        End Select
    End If
End Sub

Private Sub CutThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTopicProp.SelectedItem.Tag
            Case bdFactoids
                frmMDI.EditCut Me.Tag & "F" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTriggers
                frmMDI.EditCut Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
        End Select
    End If
End Sub

Private Sub CopyThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTopicProp.SelectedItem.Tag
            Case bdFactoids
                frmMDI.EditCopy Me.Tag & "F" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTriggers
                frmMDI.EditCopy Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
        End Select
        btnPaste.Enabled = True
    End If
End Sub

Private Sub PasteThing()
    Select Case tabTopicProp.SelectedItem.Tag
        Case bdFactoids
            If frmMDI.BufferType = bdEditFactoid Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdTriggers
            If frmMDI.BufferType = bdEditTrigger Then
                frmMDI.EditPaste Me.Tag
            End If
    End Select
End Sub

Private Sub InsertThing()
    Select Case tabTopicProp.SelectedItem.Tag
        Case bdFactoids
            frmMDI.EditAdd Me.Tag, bdEditFactoid
        Case bdTriggers
            frmMDI.EditAdd Me.Tag, bdEditTrigger
    End Select
End Sub

Private Sub btnApply_Click()
    UpdateTopic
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

Private Sub btnInsert_Click()
    InsertThing
End Sub

Private Sub btnOk_Click()
    UpdateTopic
    Unload Me
End Sub


Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub chkDefault_Click()
    SetDirty True
End Sub

Private Sub cmbAction_Click()
    If cmbAction.ListIndex > -1 Then
        SetActionRef cmbAction.ItemData(cmbAction.ListIndex)
        SetDirty True
    End If
End Sub

Private Sub cmbActionRef_Change()
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub tabTopicProp_Click()
    Select Case tabTopicProp.SelectedItem.Tag
        Case bdGeneral
            fraTopic(0).ZOrder 0
        Case bdFactoids
            fraTopic(1).ZOrder 0
            ListFactoids
        Case bdTriggers
            fraTopic(1).ZOrder 0
            btnInsert.Enabled = True
            ListTriggers
    End Select
End Sub

Public Sub ListTriggers()
    Dim c As Integer
    If tabTopicProp.SelectedItem.Tag = bdTriggers Then
        lblAttached.Caption = "Triggers Attached to Topic:"
        lstThings.Clear
        For c = 1 To TopicX.Triggers.Count
            lstThings.AddItem TriggerName(TopicX.Triggers(c).TriggerType) & " " & TopicX.Triggers(c).Name
            lstThings.ItemData(lstThings.NewIndex) = TopicX.Triggers(c).Index
        Next c
    End If
End Sub

Public Sub ListFactoids()
    Dim c As Integer
    lblAttached.Caption = "Factoids Required for Topic:"
    lstThings.Clear
    For c = 1 To TopicX.Factoids.Count
        lstThings.AddItem TopicX.Factoids(c).Text
        lstThings.ItemData(lstThings.NewIndex) = TopicX.Factoids(c).Index
    Next c
End Sub

Public Sub ShowTopic(InTree As TreeView, InMons As Creature, InConvo As Conversation, InTopic As Topic)
    Dim c As Integer
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set CreatureX = InMons
    Set ConvoX = InConvo
    Set TopicX = InTopic
    Me.Caption = "Topic [" & TopicX.Say & "]"
    txtSay.Text = TopicX.Say
    chkDefault.Value = TopicX.Default * CInt(True)
    txtReply.Text = TopicX.Reply
    cmbAction.ListIndex = TopicX.Action
    Select Case cmbAction.ItemData(cmbAction.ListIndex)
        Case bdActionAdd, bdActionReplace, bdActionSetConvo
            For c = 1 To cmbActionRef.ListCount
                If cmbActionRef.ItemData(c - 1) = TopicX.ActionRef Then
                    cmbActionRef.ListIndex = c - 1
                    Exit For
                End If
            Next c
    End Select
    ListTriggers
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Sub UpdateTopic()
    TopicX.Say = txtSay.Text
    TopicX.Default = chkDefault.Value * CInt(True)
    TopicX.Reply = txtReply.Text
    TopicX.Action = cmbAction.ItemData(cmbAction.ListIndex)
    If cmbActionRef.ListIndex > -1 Then
        TopicX.ActionRef = cmbActionRef.ItemData(cmbActionRef.ListIndex)
    End If
    ' Update ProjectList
    TreeViewX.Nodes(Me.Tag).Text = TopicX.Say
    SetDirty False
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Private Sub txtReply_Change()
    SetDirty True
End Sub

Private Sub txtSay_Change()
    SetDirty True
End Sub
