VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmConvoProp 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Conversation Properties"
   ClientHeight    =   4005
   ClientLeft      =   45
   ClientTop       =   360
   ClientWidth     =   5925
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   ScaleHeight     =   4005
   ScaleWidth      =   5925
   Begin VB.Frame fraConvoProp 
      Caption         =   "Description"
      Height          =   2895
      Index           =   0
      Left            =   180
      TabIndex        =   4
      Top             =   420
      Width           =   5535
      Begin VB.CheckBox chkDefault 
         Caption         =   "Current Default Convo?"
         Height          =   195
         Left            =   3240
         TabIndex        =   20
         Top             =   240
         Width           =   2055
      End
      Begin VB.TextBox txtFirstTalk 
         Height          =   675
         Left            =   120
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   8
         Text            =   "Am_ConvoProp.frx":0000
         Top             =   1080
         Width           =   5175
      End
      Begin VB.TextBox txtName 
         Height          =   285
         Left            =   120
         TabIndex        =   7
         Text            =   "123456789012345678901234567890"
         Top             =   480
         Width           =   5175
      End
      Begin VB.TextBox txtSecondTalk 
         Height          =   675
         Left            =   120
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   6
         Text            =   "Am_ConvoProp.frx":0006
         Top             =   2100
         Width           =   5175
      End
      Begin VB.CheckBox chkHaveTalked 
         Caption         =   "Have Approached?"
         Height          =   195
         Left            =   3240
         TabIndex        =   5
         Top             =   840
         Width           =   1995
      End
      Begin VB.Label Label1 
         Caption         =   "Says when first approach to Talk"
         Height          =   195
         Index           =   0
         Left            =   120
         TabIndex        =   11
         Top             =   840
         Width           =   2595
      End
      Begin VB.Label lblName 
         Caption         =   "Name"
         Height          =   195
         Index           =   1
         Left            =   120
         TabIndex        =   10
         Top             =   240
         Width           =   615
      End
      Begin VB.Label Label1 
         Caption         =   "Says for each approach after the first"
         Height          =   195
         Index           =   4
         Left            =   120
         TabIndex        =   9
         Top             =   1815
         Width           =   3015
      End
   End
   Begin VB.Frame fraConvoProp 
      BorderStyle     =   0  'None
      Height          =   2895
      Index           =   1
      Left            =   180
      TabIndex        =   12
      Top             =   420
      Width           =   5595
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
      Begin VB.CommandButton btnCut 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Cut"
         Height          =   315
         Left            =   4440
         TabIndex        =   15
         Top             =   960
         Width           =   1095
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Height          =   315
         Left            =   4440
         TabIndex        =   14
         Top             =   1380
         Width           =   1095
      End
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Height          =   315
         Left            =   4440
         TabIndex        =   13
         Top             =   1800
         Width           =   1095
      End
      Begin VB.Label lblAttached 
         Caption         =   "Topics for this Conversation"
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
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3540
      TabIndex        =   1
      Top             =   3600
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabConvoProp 
      Height          =   3435
      Left            =   60
      TabIndex        =   0
      Top             =   60
      Width           =   5775
      _ExtentX        =   10186
      _ExtentY        =   6059
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   2
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Topics"
            Key             =   ""
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmConvoProp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim CreatureX As Creature
Dim ConversationX As Conversation
Dim Dirty As Integer

Const bdGeneral = 1
Const bdTopics = 2

Public Sub ListTopics()
    Dim c As Integer
    If tabConvoProp.SelectedItem.Tag = bdTopics Then
        lstThings.Clear
        For c = 1 To ConversationX.Topics.Count
            If ConversationX.Topics(c).Default = True Then
                lstThings.AddItem "<Default> " & ConversationX.Topics(c).Say
            Else
                lstThings.AddItem ConversationX.Topics(c).Say
            End If
            lstThings.ItemData(lstThings.NewIndex) = ConversationX.Topics(c).Index
        Next c
    End If
End Sub

Private Sub CutThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabConvoProp.SelectedItem.Tag
            Case bdTopics
                frmMDI.EditCut Me.Tag & "Q" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabConvoProp.SelectedItem.Tag
            Case bdTopics
                frmMDI.EditProperties Me.Tag & "Q" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub InsertThing()
    Select Case tabConvoProp.SelectedItem.Tag
       Case bdTopics
           frmMDI.EditAdd Me.Tag, bdEditTopic
    End Select
End Sub

Private Sub CopyThing()
    Select Case tabConvoProp.SelectedItem.Tag
       Case bdTopics
           frmMDI.EditCopy Me.Tag & "Q" & lstThings.ItemData(lstThings.ListIndex)
    End Select
End Sub

Private Sub PasteThing()
    Select Case tabConvoProp.SelectedItem.Tag
    Case bdTopics
        If frmMDI.BufferType = bdEditTopic Then
           frmMDI.EditPaste Me.Tag
        End If
    End Select
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Private Sub UpdateConvo()
    ConversationX.Name = txtName.Text
    If chkDefault.Value > 0 Then
        CreatureX.CurrentConvo = ConversationX.Index
    End If
    ConversationX.FirstTalk = txtFirstTalk.Text
    ConversationX.HaveTalked = chkHaveTalked.Value * CInt(True)
    ConversationX.SecondTalk = txtSecondTalk.Text
    TreeViewX.Nodes(Me.Tag).Text = ConversationX.Name
    SetDirty False
End Sub

Public Sub ShowConvo(InTree As TreeView, InCreature As Creature, InConvo As Conversation)
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set CreatureX = InCreature
    Set ConversationX = InConvo
    Me.Caption = "Conversation [" & ConversationX.Name & "]"
    txtName.Text = ConversationX.Name
    chkDefault.Value = (CreatureX.CurrentConvo = ConversationX.Index) * CInt(True)
    txtFirstTalk.Text = ConversationX.FirstTalk
    chkHaveTalked.Value = ConversationX.HaveTalked * CInt(True)
    txtSecondTalk.Text = ConversationX.SecondTalk
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Sub btnApply_Click()
    UpdateConvo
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
    UpdateConvo
    Unload Me
End Sub

Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub chkDefault_Click()
    SetDirty True
End Sub

Private Sub chkHaveTalked_Click()
    SetDirty True
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub tabConvoProp_Click()
    Select Case tabConvoProp.SelectedItem.Tag
        Case bdGeneral
            fraConvoProp(0).ZOrder 0
        Case bdTopics
            fraConvoProp(1).ZOrder 0
            ListTopics
    End Select
End Sub

Private Sub txtFirstTalk_Change()
    SetDirty True
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub

Private Sub txtSecondTalk_Change()
    SetDirty True
End Sub
