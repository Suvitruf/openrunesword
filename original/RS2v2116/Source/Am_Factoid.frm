VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmFactoid 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Factoid Properties"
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
   Begin VB.TextBox txtText 
      Height          =   2835
      Left            =   180
      MultiLine       =   -1  'True
      ScrollBars      =   2  'Vertical
      TabIndex        =   5
      Text            =   "Am_Factoid.frx":0000
      Top             =   480
      Width           =   5475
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
   Begin VB.Frame fraItemProp 
      BorderStyle     =   0  'None
      Height          =   2955
      Index           =   0
      Left            =   120
      TabIndex        =   0
      Top             =   420
      Width           =   5655
   End
   Begin ComctlLib.TabStrip tabItemProp 
      Height          =   3435
      Left            =   60
      TabIndex        =   4
      Top             =   60
      Width           =   5775
      _ExtentX        =   10186
      _ExtentY        =   6059
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   1
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmFactoid"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim Dirty As Integer
Dim TreeViewX As TreeView
Dim FactoidX As Factoid

Private Sub InitGame()

End Sub

Public Sub ShowFactoid(InTree As TreeView, InFactoid As Factoid)
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set FactoidX = InFactoid
    txtText.Text = FactoidX.Text
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Sub UpdateFactoid()
    FactoidX.Text = txtText.Text
    ' Update name in project list
    TreeViewX.Nodes(Me.Tag).Text = FactoidX.Text
    SetDirty False
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Private Sub btnApply_Click()
    UpdateFactoid
End Sub

Private Sub btnCancel_Click()
    Unload Me
End Sub

Private Sub btnOk_Click()
    UpdateFactoid
    Unload Me
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub txtText_Change()
    SetDirty True
End Sub
