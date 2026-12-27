VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmItem 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Item Properties"
   ClientHeight    =   4005
   ClientLeft      =   1230
   ClientTop       =   1545
   ClientWidth     =   6240
   ForeColor       =   &H80000008&
   Icon            =   "Am_item.frx":0000
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   267
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   416
   Begin VB.Frame fraItemProp 
      BorderStyle     =   0  'None
      Height          =   2955
      Index           =   0
      Left            =   120
      TabIndex        =   4
      Top             =   420
      Width           =   5955
      Begin VB.Frame Frame2 
         Caption         =   "Attributes"
         Height          =   2895
         Left            =   3780
         TabIndex        =   59
         Top             =   0
         Width           =   2115
         Begin VB.CheckBox chkSoftCapacity 
            Caption         =   "Soft"
            Height          =   195
            Left            =   120
            TabIndex        =   74
            Top             =   2100
            Width           =   615
         End
         Begin VB.PictureBox picItem 
            AutoRedraw      =   -1  'True
            BackColor       =   &H00808080&
            Height          =   1500
            Left            =   885
            ScaleHeight     =   96
            ScaleMode       =   3  'Pixel
            ScaleWidth      =   64
            TabIndex        =   73
            Top             =   885
            Width           =   1020
         End
         Begin VB.TextBox txtBulk 
            Height          =   285
            Left            =   120
            MaxLength       =   5
            TabIndex        =   67
            Text            =   "99999"
            Top             =   1680
            Width           =   555
         End
         Begin VB.TextBox txtCapacity 
            Height          =   285
            Left            =   1440
            MaxLength       =   5
            TabIndex        =   66
            Text            =   "99999"
            Top             =   480
            Width           =   555
         End
         Begin VB.TextBox txtWeight 
            Height          =   285
            Left            =   120
            MaxLength       =   5
            TabIndex        =   65
            Text            =   "99999"
            Top             =   1080
            Width           =   555
         End
         Begin VB.TextBox txtCount 
            Height          =   285
            Left            =   780
            MaxLength       =   5
            TabIndex        =   64
            Text            =   "99999"
            Top             =   480
            Width           =   555
         End
         Begin VB.TextBox txtValue 
            Height          =   285
            Left            =   135
            MaxLength       =   5
            TabIndex        =   63
            Text            =   "99999"
            Top             =   480
            Width           =   555
         End
         Begin VB.CommandButton btnBrowse 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Browse..."
            Height          =   315
            Left            =   525
            TabIndex        =   62
            Top             =   2460
            Width           =   1095
         End
         Begin VB.CommandButton btnBrowseLeft 
            Caption         =   "<"
            Height          =   315
            Left            =   225
            TabIndex        =   61
            Top             =   2460
            Width           =   285
         End
         Begin VB.CommandButton btnBrowseRight 
            Caption         =   ">"
            Height          =   315
            Left            =   1635
            TabIndex        =   60
            Top             =   2460
            Width           =   285
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Bulk"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   5
            Left            =   120
            TabIndex        =   72
            Top             =   1440
            Width           =   675
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Capacity"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   6
            Left            =   1380
            TabIndex        =   71
            Top             =   240
            Width           =   675
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Weight"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   4
            Left            =   120
            TabIndex        =   70
            Top             =   840
            Width           =   675
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Count"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   7
            Left            =   780
            TabIndex        =   69
            Top             =   240
            Width           =   615
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Value"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   17
            Left            =   135
            TabIndex        =   68
            Top             =   240
            Width           =   555
         End
      End
      Begin VB.Frame Frame1 
         Caption         =   "Description"
         Height          =   2895
         Left            =   60
         TabIndex        =   5
         Top             =   0
         Width           =   3615
         Begin VB.CheckBox chkCombine 
            Caption         =   "Can combine"
            Height          =   195
            Left            =   1860
            TabIndex        =   18
            Top             =   240
            Width           =   1395
         End
         Begin VB.CheckBox chkDescription 
            Caption         =   "Use as Description"
            Height          =   195
            Left            =   1860
            TabIndex        =   8
            Top             =   840
            Width           =   1635
         End
         Begin VB.TextBox txtComments 
            Height          =   1695
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   7
            Top             =   1080
            Width           =   3375
         End
         Begin VB.TextBox txtName 
            Height          =   285
            Left            =   120
            TabIndex        =   6
            Text            =   "123456789012345678901234567890"
            Top             =   480
            Width           =   3405
         End
         Begin VB.Label Label1 
            Caption         =   "Comments"
            Height          =   195
            Index           =   21
            Left            =   120
            TabIndex        =   10
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label lblName 
            Caption         =   "Name"
            Height          =   195
            Index           =   1
            Left            =   120
            TabIndex        =   9
            Top             =   240
            Width           =   615
         End
      End
   End
   Begin VB.Frame fraItemProp 
      BorderStyle     =   0  'None
      Height          =   2955
      Index           =   1
      Left            =   120
      TabIndex        =   11
      Top             =   420
      Width           =   5955
      Begin VB.CheckBox chkIsEquipped 
         Caption         =   "Is Equipped?"
         Height          =   195
         Left            =   3960
         TabIndex        =   58
         Top             =   120
         Width           =   1275
      End
      Begin VB.Frame fraItem 
         Caption         =   "Damage"
         Height          =   2415
         Index           =   1
         Left            =   2400
         TabIndex        =   40
         Top             =   480
         Width           =   1995
         Begin VB.ComboBox cmbAmmo 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   47
            Top             =   1920
            Width           =   1740
         End
         Begin VB.TextBox txtDamageBonus 
            Height          =   285
            Left            =   1500
            TabIndex        =   43
            Text            =   "999"
            Top             =   1320
            Width           =   375
         End
         Begin VB.ComboBox cmbDamage 
            Appearance      =   0  'Flat
            Height          =   315
            Left            =   900
            Style           =   2  'Dropdown List
            TabIndex        =   42
            Top             =   900
            Width           =   975
         End
         Begin VB.ComboBox cmbDamageType 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   41
            Top             =   480
            Width           =   1740
         End
         Begin VB.Label lblAmmo 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Ammo Type"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   120
            TabIndex        =   48
            Top             =   1680
            Width           =   1695
         End
         Begin VB.Label lblDamageBonus 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Damage Bonus"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   120
            TabIndex        =   46
            Top             =   1380
            Width           =   1245
         End
         Begin VB.Label lblDamageType 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Damage Type"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   120
            TabIndex        =   45
            Top             =   240
            Width           =   1695
         End
         Begin VB.Label lblDamage 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Damage"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   120
            TabIndex        =   44
            Top             =   945
            Width           =   645
         End
      End
      Begin VB.Frame fraItem 
         Caption         =   "Attack"
         Height          =   2415
         Index           =   0
         Left            =   120
         TabIndex        =   30
         Top             =   480
         Width           =   2115
         Begin VB.TextBox txtDefense 
            Height          =   285
            Left            =   1560
            MaxLength       =   3
            TabIndex        =   35
            Text            =   "999"
            Top             =   960
            Width           =   375
         End
         Begin VB.TextBox txtAttackBonus 
            Height          =   285
            Left            =   1560
            TabIndex        =   34
            Text            =   "999"
            Top             =   600
            Width           =   375
         End
         Begin VB.TextBox txtActionPoints 
            Height          =   285
            Left            =   1560
            MaxLength       =   3
            TabIndex        =   33
            Text            =   "999"
            Top             =   240
            Width           =   375
         End
         Begin VB.ComboBox cmbRange 
            Height          =   315
            Left            =   180
            Style           =   2  'Dropdown List
            TabIndex        =   32
            Top             =   1560
            Width           =   1740
         End
         Begin VB.CheckBox chkTwoHanded 
            Caption         =   "Requires two hands?"
            Height          =   195
            Left            =   180
            TabIndex        =   31
            Top             =   2040
            Width           =   1815
         End
         Begin VB.TextBox txtArmor 
            Height          =   285
            Left            =   1560
            MaxLength       =   3
            TabIndex        =   49
            Text            =   "999"
            Top             =   600
            Width           =   375
         End
         Begin VB.Label lblDefense 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Defense Bonus"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   180
            TabIndex        =   39
            Top             =   1020
            Width           =   1275
         End
         Begin VB.Label lblAttackBonus 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Attack Bonus"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   180
            TabIndex        =   38
            Top             =   660
            Width           =   1215
         End
         Begin VB.Label lblActionPoints 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Action Points"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   180
            TabIndex        =   37
            Top             =   300
            Width           =   1065
         End
         Begin VB.Label lblRange 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Range"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   180
            TabIndex        =   36
            Top             =   1320
            Width           =   1695
         End
         Begin VB.Label lblResistance 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Resistance %"
            ForeColor       =   &H80000008&
            Height          =   195
            Left            =   180
            TabIndex        =   57
            Top             =   660
            Width           =   1215
         End
      End
      Begin VB.CommandButton btnReGen 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "ReGen Now"
         Height          =   315
         Left            =   2490
         TabIndex        =   21
         Top             =   60
         Visible         =   0   'False
         Width           =   1095
      End
      Begin VB.CheckBox chkKey 
         Height          =   195
         Index           =   3
         Left            =   2820
         TabIndex        =   28
         Top             =   120
         Visible         =   0   'False
         Width           =   195
      End
      Begin VB.CheckBox chkKey 
         Height          =   195
         Index           =   4
         Left            =   3000
         TabIndex        =   27
         Top             =   120
         Visible         =   0   'False
         Width           =   195
      End
      Begin VB.CheckBox chkKey 
         Height          =   195
         Index           =   5
         Left            =   3180
         TabIndex        =   26
         Top             =   120
         Visible         =   0   'False
         Width           =   195
      End
      Begin VB.CheckBox chkKey 
         Height          =   195
         Index           =   6
         Left            =   3360
         TabIndex        =   25
         Top             =   120
         Visible         =   0   'False
         Width           =   195
      End
      Begin VB.CheckBox chkKey 
         Height          =   195
         Index           =   7
         Left            =   3540
         TabIndex        =   24
         Top             =   120
         Visible         =   0   'False
         Width           =   195
      End
      Begin VB.ComboBox cmbFamily 
         Height          =   315
         Left            =   660
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   22
         Top             =   60
         Width           =   1680
      End
      Begin VB.Frame fraItem 
         Caption         =   "Armor"
         Height          =   2415
         Index           =   2
         Left            =   2400
         TabIndex        =   50
         Top             =   480
         Width           =   1995
         Begin VB.ComboBox cmbWearType 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   53
            Top             =   480
            Width           =   1740
         End
         Begin VB.ComboBox cmbResistanceType 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   52
            Top             =   1200
            Width           =   1740
         End
         Begin VB.ComboBox cmbResistanceBonus 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   51
            Top             =   1920
            Width           =   1740
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Armor Type"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   1
            Left            =   120
            TabIndex        =   56
            Top             =   240
            Width           =   1695
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Resistance Bonus Type"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   55
            Top             =   960
            Width           =   1695
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Resistance Bonus"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   12
            Left            =   120
            TabIndex        =   54
            Top             =   1680
            Width           =   1695
         End
      End
      Begin VB.Label lblKey 
         Caption         =   "Key"
         Height          =   195
         Left            =   2460
         TabIndex        =   29
         Top             =   120
         Visible         =   0   'False
         Width           =   315
      End
      Begin VB.Label Label1 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         BackStyle       =   0  'Transparent
         Caption         =   "Family"
         ForeColor       =   &H80000008&
         Height          =   195
         Index           =   0
         Left            =   120
         TabIndex        =   23
         Top             =   120
         Width           =   615
      End
   End
   Begin VB.Frame fraItemProp 
      BorderStyle     =   0  'None
      Height          =   2955
      Index           =   2
      Left            =   120
      TabIndex        =   12
      Top             =   420
      Width           =   5955
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Height          =   315
         Left            =   4800
         TabIndex        =   20
         Top             =   1800
         Width           =   1095
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Height          =   315
         Left            =   4800
         TabIndex        =   19
         Top             =   1380
         Width           =   1095
      End
      Begin VB.ListBox lstThings 
         Height          =   2400
         Left            =   60
         TabIndex        =   16
         Top             =   360
         Width           =   4635
      End
      Begin VB.CommandButton btnEdit 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Edit..."
         Height          =   315
         Left            =   4800
         TabIndex        =   15
         Top             =   2400
         Width           =   1095
      End
      Begin VB.CommandButton btnInsert 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "New"
         Height          =   315
         Left            =   4800
         TabIndex        =   14
         Top             =   360
         Width           =   1095
      End
      Begin VB.CommandButton btnCut 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Cut"
         Height          =   315
         Left            =   4800
         TabIndex        =   13
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label lblAttached 
         Caption         =   "Triggers Attached to Item"
         Height          =   195
         Left            =   60
         TabIndex        =   17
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
      Left            =   5040
      TabIndex        =   2
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2640
      TabIndex        =   1
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3840
      TabIndex        =   0
      Top             =   3600
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabItemProp 
      Height          =   3435
      Left            =   60
      TabIndex        =   3
      Top             =   60
      Width           =   6075
      _ExtentX        =   10716
      _ExtentY        =   6059
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   4
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Type"
            Key             =   ""
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Contents"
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
      Left            =   180
      Top             =   3540
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
End
Attribute VB_Name = "frmItem"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim ItemX As Item
Dim Dirty As Integer
Dim TmpPictureFile As String
Dim PictureDir As String

Const bdGeneral = 1
Const bdForm = 2
Const bdItems = 3
Const bdTriggers = 4

Private Sub CopyThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabItemProp.SelectedItem.Tag
            Case bdTriggers
                frmMDI.EditCopy Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCopy Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
        End Select
    End If
End Sub

Private Sub PasteThing()
    Select Case tabItemProp.SelectedItem.Tag
        Case bdTriggers
            If frmMDI.BufferType = bdEditTrigger Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdItems
            If frmMDI.BufferType = bdEditItem Then
                frmMDI.EditPaste Me.Tag
            End If
    End Select
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabItemProp.SelectedItem.Tag
            Case bdTriggers
                frmMDI.EditProperties Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditProperties Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
        End Select
    End If
End Sub

Private Sub CutThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabItemProp.SelectedItem.Tag
            Case bdTriggers
                frmMDI.EditCut Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCut Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
        End Select
    End If
End Sub

Private Sub btnApply_Click()
    UpdateItem
    ShowItem TreeViewX, ItemX
End Sub

Private Sub btnBrowse_Click()
    OpenPictureFile
    SetDirty True
End Sub

Private Sub btnBrowseLeft_Click()
    NextPictureFile -1
    SetDirty True
End Sub

Private Sub btnBrowseRight_Click()
    NextPictureFile 1
    SetDirty True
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
    UpdateItem
    Unload Me
End Sub

Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub btnReGen_Click()
    Dim ItemZ As Item
    UpdateItem
    If ItemX.Items.Count > 0 Then
        For Each ItemZ In ItemX.Items
            frmMDI.EditDelete Me.Tag & "I" & ItemZ.Index
        Next ItemZ
    End If
    MakeItem ItemX
    ShowItem TreeViewX, ItemX
    If ItemX.Items.Count > 0 Then
        For Each ItemZ In ItemX.Items
            frmMDI.ShowItem frmMDI.ObjectListX, TreeViewX, Me.Tag, ItemZ
        Next ItemZ
    End If
    UpdateItem
End Sub

Private Sub chkCombine_Click()
    SetDirty True
End Sub

Private Sub chkDescription_Click()
    SetDirty True
End Sub

Private Sub chkIsEquipped_Click()
    SetDirty True
End Sub

Private Sub chkKey_Click(Index As Integer)
    SetDirty True
End Sub

Private Sub chkSoftCapacity_Click()
    SetDirty True
End Sub

Private Sub chkTwoHanded_Click()
    SetDirty True
End Sub

Private Sub cmbAmmo_Click()
    SetDirty True
End Sub

Private Sub cmbDamage_Click()
    SetDirty True
End Sub

Private Sub cmbDamageType_Click()
    SetDirty True
End Sub

Private Sub cmbFamily_Click()
    ShowItemClass cmbFamily.ItemData(cmbFamily.ListIndex)
    SetDirty True
End Sub

Private Sub cmbRange_Click()
    SetDirty True
End Sub

Private Sub cmbResistanceBonus_Click()
    SetDirty True
End Sub

Private Sub cmbResistanceType_Click()
    SetDirty True
End Sub

Private Sub cmbWearType_Click()
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub InitGame()
    Dim c As Integer, j As Integer, i As Integer
    Screen.MousePointer = 11    ' Hourglass
    ' Damage combo boxes (dice)
    cmbDamage.AddItem "None"
    For i = 1 To 255
        If i < 26 Then
            cmbDamage.AddItem Str$((i - 1) Mod 5 + 1) & "d" & Trim$(Str$(Int(((i - 1) Mod 25) / 5) * 2 + 4))
        Else
            cmbDamage.AddItem Str$((i - 1) Mod 5 + 1) & "d" & Trim$(Str$(Int(((i - 1) Mod 25) / 5) * 2 + 4)) & "+" & Trim$(Str$(Int((i - 1) / 25)))
        End If
    Next i
    ' Set up Item Type list
    c = 0
    Do Until SetUpItemFamily(c) = ""
        cmbFamily.AddItem SetUpItemFamily(c)
        cmbFamily.ItemData(cmbFamily.NewIndex) = c
        c = c + 1
    Loop
    ' Set up Item Class
    cmbDamageType.Clear
    For c = 1 To 8
        cmbDamageType.AddItem SetUpResistanceType(c)
    Next c
    ' Set up ResistanceType
    cmbResistanceType.Clear
    For c = 0 To 8
        cmbResistanceType.AddItem SetUpResistanceType(c)
    Next c
    
    cmbResistanceBonus.Clear
    cmbResistanceBonus.AddItem "<None>"
    cmbResistanceBonus.AddItem "10%"
    cmbResistanceBonus.AddItem "20%"
    cmbResistanceBonus.AddItem "30%"
    cmbResistanceBonus.AddItem "40%"
    cmbResistanceBonus.AddItem "50%"
    cmbResistanceBonus.AddItem "60%"
    cmbResistanceBonus.AddItem "70%"
    cmbResistanceBonus.AddItem "80%"
    cmbResistanceBonus.AddItem "90%"
    cmbResistanceBonus.AddItem "Immune"
    cmbResistanceBonus.AddItem "Double Damage"
    cmbResistanceBonus.AddItem "Triple Damage"

    cmbRange.AddItem "Short"
    cmbRange.AddItem "Medium"
    cmbRange.AddItem "Long"
    
    cmbAmmo.AddItem "Arrow (Short)"
    cmbAmmo.AddItem "Arrow (Long)"
    cmbAmmo.AddItem "Sling (Light)"
    cmbAmmo.AddItem "Sling (Heavy)"
    cmbAmmo.AddItem "Gun (Small)"
    cmbAmmo.AddItem "Gun (Large)"
    cmbAmmo.AddItem "Energy (Low)"
    cmbAmmo.AddItem "Energy (High)"
    
    cmbWearType.AddItem "Body"
    cmbWearType.AddItem "Helm"
    cmbWearType.AddItem "Glove"
    cmbWearType.AddItem "Bracelet"
    cmbWearType.AddItem "Backpack"
    cmbWearType.AddItem "Shield"
    cmbWearType.AddItem "Boots"
    cmbWearType.AddItem "Necklace"
    cmbWearType.AddItem "Belt"
    cmbWearType.AddItem "Ring"
    
    Screen.MousePointer = 0    ' Normal
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Public Sub ShowItem(InTree As TreeView, InItem As Item)
    Dim c As Integer, IsKey As Integer
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set ItemX = InItem
    Me.Caption = "Item [" & ItemX.Name & "]"
    txtName.Text = ItemX.NameText
    chkCombine.Value = ItemX.CanCombine * CInt(True)
    chkDescription.Value = ItemX.UseDescription * CInt(True)
    txtComments.Text = ItemX.Comments
    For c = 0 To cmbFamily.ListCount
        If cmbFamily.ItemData(c) = ItemX.Family Then
            cmbFamily.ListIndex = c
            Exit For
        End If
    Next c
    ' Special display for Keys
    For c = 3 To 7
        chkKey(c).Value = ItemX.KeyBit(c) * CInt(True)
        chkKey(c).Visible = IsKey
    Next c
    ShowItemClass ItemX.Family
    txtValue.Text = Format(ItemX.Value)
    txtCount.Text = Format(ItemX.Count)
    txtWeight.Text = Format(ItemX.WeightEmpty)
    txtBulk.Text = Format(ItemX.Bulk)
    txtCapacity.Text = Format(ItemX.Capacity)
    chkSoftCapacity.Value = ItemX.SoftCapacity * CInt(True)
    
    chkIsEquipped.Value = ItemX.IsReady * CInt(True)
    
    txtActionPoints.Text = Format(ItemX.ActionPoints)
    txtAttackBonus.Text = Format(ItemX.AttackBonus)
    txtDefense.Text = Format(ItemX.Defense)
    cmbRange.ListIndex = ItemX.RangeType
    chkTwoHanded.Value = (ItemX.WearType = 11) * CInt(True)
    
    cmbDamageType.ListIndex = Greatest(ItemX.DamageType - 1, 0)
    cmbDamage.ListIndex = ItemX.Damage
    txtDamageBonus.Text = Format(ItemX.DamageBonus)
    cmbAmmo.ListIndex = ItemX.ShootType
    
    txtArmor.Text = Format(ItemX.Resistance)
    cmbWearType.ListIndex = Least(ItemX.WearType, 9)
    cmbResistanceType.ListIndex = ItemX.ResistanceType
    cmbResistanceBonus.ListIndex = ItemX.ResistanceBonus
    
    ' Show correct info based on tab
    Select Case tabItemProp.SelectedItem.Tag
        Case bdGeneral
            fraItemProp(0).ZOrder 0
        Case bdForm
            fraItemProp(1).ZOrder 0
        Case bdItems, bdTriggers
            fraItemProp(2).ZOrder 0
    End Select
    ' Show Item Picture
    TmpPictureFile = ItemX.PictureFile
    PictureDir = App.Path & "\data\graphics\items"
    If ItemX.PictureFile <> "" Then
        ShowItemPicture TmpPictureFile
    End If
    ListItems
    ListTriggers
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Sub ShowItemClass(Index As Integer)
    Dim c As Integer, IsKey As Integer
    ' If Key or Lock then show as should
    IsKey = (Index = 1 Or Index = 15)
    lblKey.Visible = IsKey
    For c = 3 To 7
        chkKey(c).Visible = IsKey
    Next c
    btnReGen.Visible = False
    Select Case Index
        Case 0, 1, 2, 3, 14, 15, 16, 17 ' <None>
            fraItem(0).Visible = False
            fraItem(1).Visible = False
            fraItem(2).Visible = False
        Case 4  ' Armor
            fraItem(0).Visible = True
            lblResistance.Visible = True
            txtArmor.Visible = True
            lblAttackBonus.Visible = False
            txtAttackBonus.Visible = False
            lblRange.Visible = False
            cmbRange.Visible = False
            chkTwoHanded.Visible = False
            fraItem(1).Visible = False
            fraItem(2).Visible = True
        Case 5  ' Weapon (Melee)
            fraItem(0).Visible = True
            lblActionPoints.Visible = True
            txtActionPoints.Visible = True
            lblResistance.Visible = False
            txtArmor.Visible = False
            lblAttackBonus.Visible = True
            txtAttackBonus.Visible = True
            lblDefense.Visible = True
            txtDefense.Visible = True
            lblRange.Visible = True
            cmbRange.Visible = True
            chkTwoHanded.Visible = True
            fraItem(1).Visible = True
            lblDamageType.Visible = True
            cmbDamageType.Visible = True
            lblDamage.Visible = True
            cmbDamage.Visible = True
            lblDamageBonus.Visible = True
            txtDamageBonus.Visible = True
            lblAmmo.Visible = False
            cmbAmmo.Visible = False
            fraItem(2).Visible = False
        Case 6  ' Weapon (Ammo)
            fraItem(0).Visible = True
            lblActionPoints.Visible = False
            txtActionPoints.Visible = False
            lblResistance.Visible = False
            txtArmor.Visible = False
            lblAttackBonus.Visible = True
            txtAttackBonus.Visible = True
            lblDefense.Visible = False
            txtDefense.Visible = False
            lblRange.Visible = False
            cmbRange.Visible = False
            chkTwoHanded.Visible = False
            fraItem(1).Visible = True
            lblDamageType.Visible = True
            cmbDamageType.Visible = True
            lblDamage.Visible = True
            cmbDamage.Visible = True
            lblDamageBonus.Visible = True
            txtDamageBonus.Visible = True
            lblAmmo.Visible = True
            cmbAmmo.Visible = True
            fraItem(2).Visible = False
        Case 7  ' Weapon (Ranged)
            fraItem(0).Visible = True
            lblActionPoints.Visible = True
            txtActionPoints.Visible = True
            lblResistance.Visible = False
            txtArmor.Visible = False
            lblAttackBonus.Visible = True
            txtAttackBonus.Visible = True
            lblDefense.Visible = True
            txtDefense.Visible = True
            lblRange.Visible = True
            cmbRange.Visible = True
            chkTwoHanded.Visible = True
            fraItem(1).Visible = True
            lblDamageType.Visible = False
            cmbDamageType.Visible = False
            lblDamage.Visible = False
            cmbDamage.Visible = False
            lblDamageBonus.Visible = True
            txtDamageBonus.Visible = True
            lblAmmo.Visible = True
            cmbAmmo.Visible = True
            fraItem(2).Visible = False
        Case 8  ' Weapon (Thrown)
            fraItem(0).Visible = True
            lblActionPoints.Visible = True
            txtActionPoints.Visible = True
            lblResistance.Visible = False
            txtArmor.Visible = False
            lblAttackBonus.Visible = True
            txtAttackBonus.Visible = True
            lblDefense.Visible = True
            txtDefense.Visible = True
            lblRange.Visible = True
            cmbRange.Visible = True
            chkTwoHanded.Visible = True
            fraItem(1).Visible = True
            lblDamageType.Visible = True
            cmbDamageType.Visible = True
            lblDamage.Visible = True
            cmbDamage.Visible = True
            lblDamageBonus.Visible = True
            txtDamageBonus.Visible = True
            lblAmmo.Visible = False
            cmbAmmo.Visible = False
            fraItem(2).Visible = False
        Case 9, 10, 11, 12, 13 ' Random Weapon, Armor, Gems, Treasure, Junk
            fraItem(0).Visible = False
            fraItem(1).Visible = False
            fraItem(2).Visible = False
            btnReGen.Visible = True
    End Select
End Sub

Public Sub ListTriggers()
    Dim c As Integer
    If tabItemProp.SelectedItem.Tag = bdTriggers Then
        lblAttached.Caption = "Triggers Attached to Item"
        lstThings.Clear
        For c = 1 To ItemX.Triggers.Count
            lstThings.AddItem TriggerName(ItemX.Triggers(c).TriggerType) & " " & ItemX.Triggers(c).Name
            lstThings.ItemData(lstThings.NewIndex) = ItemX.Triggers(c).Index
        Next c
    End If
End Sub

Private Sub InsertThing()
    Select Case tabItemProp.SelectedItem.Tag
        Case bdTriggers
            frmMDI.EditAdd Me.Tag, bdEditTrigger
        Case bdItems
            frmMDI.EditAdd Me.Tag, bdEditItem
    End Select
End Sub

Public Sub ListItems()
    Dim c As Integer
    If tabItemProp.SelectedItem.Tag = bdItems Then
        lblAttached.Caption = "Items of Item"
        lstThings.Clear
        For c = 1 To ItemX.Items.Count
            lstThings.AddItem ItemX.Items(c).Name
            lstThings.ItemData(lstThings.NewIndex) = ItemX.Items(c).Index
        Next c
    End If
End Sub

Private Sub UpdateItem()
    Dim c As Integer
    ItemX.Name = txtName.Text
    ItemX.CanCombine = chkCombine.Value * CInt(True)
    ItemX.UseDescription = chkDescription.Value * CInt(True)
    ItemX.Comments = txtComments.Text
    ItemX.Value = Val(txtValue.Text)
    ItemX.Count = Val(txtCount.Text)
    ItemX.Weight = Val(txtWeight.Text)
    ItemX.Bulk = Val(txtBulk.Text)
    ItemX.Capacity = Val(txtCapacity.Text)
    ItemX.SoftCapacity = chkSoftCapacity.Value * CInt(True)
    
    ItemX.IsReady = chkIsEquipped.Value * CInt(True)
    
    For c = 3 To 7
        ItemX.KeyBit(c) = chkKey(c).Value * CInt(True)
    Next c
    ItemX.PictureFile = TmpPictureFile
    ItemX.Family = cmbFamily.ItemData(cmbFamily.ListIndex)
    If ItemX.Family > 4 And ItemX.Family < 9 Then
        ' Weapon
        ItemX.ActionPoints = Val(txtActionPoints.Text)
        ItemX.AttackBonus = Val(txtAttackBonus.Text)
        ItemX.Defense = Val(txtDefense.Text)
        ItemX.RangeType = cmbRange.ListIndex
        If chkTwoHanded.Value > 0 Then
            ItemX.WearType = 11
        Else
            ItemX.WearType = 10
        End If
        ItemX.DamageType = cmbDamageType.ListIndex + 1
        ItemX.Damage = cmbDamage.ListIndex
        ItemX.DamageBonus = Val(txtDamageBonus.Text)
        ItemX.ShootType = cmbAmmo.ListIndex
        ItemX.Resistance = 0
    ElseIf ItemX.Family = 4 Then
        ' Armor
        ItemX.ActionPoints = Val(txtActionPoints.Text)
        ItemX.Resistance = Val(txtArmor.Text)
        ItemX.Defense = Val(txtDefense.Text)
        ItemX.RangeType = 0
        ItemX.Damage = 0
        ItemX.WearType = cmbWearType.ListIndex
        ItemX.ResistanceType = cmbResistanceType.ListIndex
        ItemX.ResistanceBonus = cmbResistanceBonus.ListIndex
    Else
        ' Everything Else
        ItemX.RangeType = 0
        ItemX.Damage = 0
        ItemX.Resistance = 0
        ItemX.Defense = 0
        ItemX.ActionPoints = 0
        ItemX.WearType = 10
        ItemX.ResistanceType = 0
        ItemX.ResistanceBonus = 0
    End If
    
    TreeViewX.Nodes(Me.Tag).Text = ItemX.Name
    SetDirty False
End Sub

Private Sub OpenPictureFile()
    On Error Resume Next
    dlgFile.FileName = App.Path & "\data\graphics\items\*.bmp"
    dlgFile.CancelError = True
    dlgFile.Filter = "Bitmaps (*.bmp)|*.bmp|All Files (*.*)|*.*"
    dlgFile.FilterIndex = 1
    dlgFile.Flags = &H2000&
    dlgFile.ShowOpen
    If Err.Number = cdlCancel Then
        Exit Sub
    End If
    ' Set cursor to hourglass
    Screen.MousePointer = 11
    ' Depending on file chosen, get other files
    TmpPictureFile = dlgFile.FileTitle
    ShowItemPicture TmpPictureFile
    SetDirty True
End Sub

Private Sub NextPictureFile(Direction As Integer)
    ' -1 is Left, 1 is Right
    Dim FileName As String, LastFile As String
    ' Count the PictureFiles
    FileName = Dir(PictureDir & "\*.bmp")
    Do Until FileName = ""
        If Direction = -1 Then  ' Left
            If LastFile = "" Then
                LastFile = "1"
            End If
            If FileName < TmpPictureFile And FileName > LastFile Then
                LastFile = FileName
            End If
        Else    ' Right
            If LastFile = "" Then
                LastFile = "~"
            End If
            If FileName > TmpPictureFile And FileName < LastFile Then
                LastFile = FileName
            End If
        End If
        FileName = Dir
    Loop
    If LastFile <> "1" And LastFile <> "~" Then
        TmpPictureFile = LastFile
        ShowItemPicture TmpPictureFile
    End If
End Sub

Private Sub ShowItemPicture(ByVal FileName As String)
    Dim x As Integer, y As Integer
    Dim bmItem As BITMAPINFO, hMemItem As Long
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, rc As Long, TransparentRGB As Long
    Dim PictureFile As String
    Screen.MousePointer = 11    ' Hourglass
    ' Load Bitmap
    PictureFile = Dir(frmMDI.Tome.LoadPath & "\" & FileName)
    If PictureFile = "" Then
        PictureFile = App.Path & "\data\graphics\items\" & FileName
    Else
        PictureFile = frmMDI.Tome.LoadPath & "\" & FileName
    End If
    frmMDI.ShowMsg "Loading Picture " & FileName & "..."
    ' Load TileSet bitmap
    ReadBitmapFile PictureFile, bmItem, hMemItem, TransparentRGB
    ' Make a copy of the current palette for the picture
    bmBlack = bmItem
    ' Then change Pure Blue to Pure Black
    ChangeColor bmBlack, TransparentRGB, 0, 0, 0
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemItem)
    ' Convert to Mask and copy to picMask (pure Blue is the mask color)
    MakeMask bmItem, bmMask, TransparentRGB
    picItem.Cls
    x = (picItem.ScaleWidth - bmItem.bmiHeader.biWidth) / 2
    y = (picItem.ScaleHeight - bmItem.bmiHeader.biHeight) / 2
    rc = SetStretchBltMode(picItem.hdc, 3)
    rc = StretchDIBits(picItem.hdc, _
        x, y, bmItem.bmiHeader.biWidth, bmItem.bmiHeader.biHeight, _
        0, 0, bmItem.bmiHeader.biWidth, bmItem.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCAND)
    rc = StretchDIBits(picItem.hdc, _
        x, y, bmItem.bmiHeader.biWidth, bmItem.bmiHeader.biHeight, _
        0, 0, bmItem.bmiHeader.biWidth, bmItem.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCPAINT)
    picItem.Refresh
    ' Release memory
    rc = GlobalUnlock(hMemItem)
    rc = GlobalFree(hMemItem)
    Screen.MousePointer = 0     ' Default
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub tabItemProp_Click()
    Select Case tabItemProp.SelectedItem.Tag
        Case bdGeneral
            fraItemProp(0).ZOrder 0
        Case bdForm
            fraItemProp(1).ZOrder 0
        Case bdItems
            fraItemProp(2).ZOrder 0
            ListItems
        Case bdTriggers
            fraItemProp(2).ZOrder 0
            ListTriggers
    End Select
End Sub

Private Sub txtArmor_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtArmor_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtBulk_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtBulk_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtCapacity_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtCapacity_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtComments_Change()
    SetDirty True
End Sub

Private Sub txtCount_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtCount_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub

Private Sub txtDefense_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtDefense_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtAttackBonus_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtAttackBonus_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtDamageBonus_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtDamageBonus_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtValue_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtValue_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtActionPoints_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtActionPoints_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtWeight_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtWeight_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub
