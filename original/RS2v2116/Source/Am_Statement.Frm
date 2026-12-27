VERSION 5.00
Begin VB.Form frmEvent 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Edit Events"
   ClientHeight    =   5445
   ClientLeft      =   1110
   ClientTop       =   2550
   ClientWidth     =   7065
   ControlBox      =   0   'False
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   363
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   471
   ShowInTaskbar   =   0   'False
   Begin VB.Frame fraSpell 
      Height          =   1935
      Left            =   60
      TabIndex        =   87
      Top             =   3420
      Width           =   5715
      Begin VB.ComboBox cmbSpellCost 
         Appearance      =   0  'Flat
         Height          =   315
         ItemData        =   "Am_Statement.frx":0000
         Left            =   4560
         List            =   "Am_Statement.frx":0002
         Style           =   2  'Dropdown List
         TabIndex        =   92
         Top             =   1500
         Width           =   975
      End
      Begin VB.TextBox txtSpell 
         Height          =   1080
         Left            =   1260
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   89
         Top             =   315
         Width           =   4275
      End
      Begin VB.ComboBox cmbSpellBook 
         Appearance      =   0  'Flat
         Height          =   315
         ItemData        =   "Am_Statement.frx":0004
         Left            =   1260
         List            =   "Am_Statement.frx":0006
         Style           =   2  'Dropdown List
         TabIndex        =   88
         Top             =   1485
         Width           =   2115
      End
      Begin VB.Label lblSpell 
         Alignment       =   1  'Right Justify
         Caption         =   "Point Cost"
         Height          =   195
         Index           =   2
         Left            =   3540
         TabIndex        =   93
         Top             =   1560
         Width           =   975
      End
      Begin VB.Label lblSpell 
         Alignment       =   1  'Right Justify
         Caption         =   "Spell"
         Height          =   195
         Index           =   0
         Left            =   120
         TabIndex        =   91
         Top             =   375
         Width           =   1095
      End
      Begin VB.Label lblSpell 
         Alignment       =   1  'Right Justify
         Caption         =   "Spell Book"
         Height          =   195
         Index           =   1
         Left            =   120
         TabIndex        =   90
         Top             =   1545
         Width           =   1095
      End
   End
   Begin VB.Frame fraCopyText 
      Height          =   1935
      Left            =   60
      TabIndex        =   58
      Top             =   3420
      Width           =   5715
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   7
         ItemData        =   "Am_Statement.frx":0008
         Left            =   1260
         List            =   "Am_Statement.frx":000A
         Style           =   2  'Dropdown List
         TabIndex        =   61
         Top             =   1500
         Width           =   1695
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   7
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   60
         Top             =   1500
         Width           =   2535
      End
      Begin VB.TextBox txtCopyText 
         Height          =   1095
         Left            =   1260
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   59
         Top             =   360
         Width           =   4275
      End
      Begin VB.Label lblCopyText 
         Alignment       =   1  'Right Justify
         Caption         =   "CopyText"
         Height          =   195
         Left            =   120
         TabIndex        =   63
         Top             =   420
         Width           =   1095
      End
      Begin VB.Label lblIfText 
         Alignment       =   1  'Right Justify
         Caption         =   "Into"
         Height          =   195
         Index           =   2
         Left            =   120
         TabIndex        =   62
         Top             =   1545
         Width           =   1095
      End
   End
   Begin VB.Frame fraSell 
      Height          =   1935
      Left            =   60
      TabIndex        =   78
      Top             =   3420
      Width           =   5715
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   11
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   85
         Top             =   1500
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   11
         ItemData        =   "Am_Statement.frx":000C
         Left            =   1260
         List            =   "Am_Statement.frx":000E
         Style           =   2  'Dropdown List
         TabIndex        =   84
         Top             =   1485
         Width           =   1695
      End
      Begin VB.TextBox txtSell 
         Height          =   840
         Left            =   1260
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   81
         Top             =   615
         Width           =   4275
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   10
         Left            =   3015
         Style           =   2  'Dropdown List
         TabIndex        =   80
         Top             =   255
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   10
         ItemData        =   "Am_Statement.frx":0010
         Left            =   1275
         List            =   "Am_Statement.frx":0012
         Style           =   2  'Dropdown List
         TabIndex        =   79
         Top             =   255
         Width           =   1695
      End
      Begin VB.Label lblSell 
         Alignment       =   1  'Right Justify
         Caption         =   "CopyText"
         Height          =   195
         Index           =   0
         Left            =   120
         TabIndex        =   86
         Top             =   300
         Width           =   1095
      End
      Begin VB.Label lblSell 
         Alignment       =   1  'Right Justify
         Caption         =   "Into"
         Height          =   195
         Index           =   2
         Left            =   120
         TabIndex        =   83
         Top             =   1545
         Width           =   1095
      End
      Begin VB.Label lblSell 
         Alignment       =   1  'Right Justify
         Caption         =   "CopyText"
         Height          =   195
         Index           =   1
         Left            =   120
         TabIndex        =   82
         Top             =   615
         Width           =   1095
      End
   End
   Begin VB.Frame fraIf 
      Height          =   1935
      Left            =   60
      TabIndex        =   3
      Top             =   3420
      Width           =   5715
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   1
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   8
         Top             =   720
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   0
         ItemData        =   "Am_Statement.frx":0014
         Left            =   1260
         List            =   "Am_Statement.frx":0016
         Style           =   2  'Dropdown List
         TabIndex        =   7
         Top             =   360
         Width           =   1695
      End
      Begin VB.ComboBox cmbOp 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   0
         Left            =   180
         Style           =   2  'Dropdown List
         TabIndex        =   6
         Top             =   720
         Width           =   1035
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   0
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   5
         Top             =   360
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   1
         Left            =   1260
         Style           =   2  'Dropdown List
         TabIndex        =   4
         Top             =   720
         Width           =   1695
      End
      Begin VB.Label lblStatement 
         Alignment       =   1  'Right Justify
         Caption         =   "If"
         Height          =   195
         Left            =   120
         TabIndex        =   12
         Top             =   420
         Width           =   1095
      End
   End
   Begin VB.Frame fraReply 
      Height          =   1935
      Left            =   60
      TabIndex        =   73
      Top             =   3420
      Width           =   5715
      Begin VB.TextBox txtReply 
         Height          =   1095
         Left            =   1260
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   75
         Top             =   360
         Width           =   4275
      End
      Begin VB.ComboBox cmbReplyStyle 
         Appearance      =   0  'Flat
         Height          =   315
         ItemData        =   "Am_Statement.frx":0018
         Left            =   1260
         List            =   "Am_Statement.frx":001A
         Style           =   2  'Dropdown List
         TabIndex        =   74
         Top             =   1500
         Width           =   1695
      End
      Begin VB.Label lblIfText 
         Alignment       =   1  'Right Justify
         Caption         =   "Style"
         Height          =   195
         Index           =   3
         Left            =   120
         TabIndex        =   77
         Top             =   1545
         Width           =   1095
      End
      Begin VB.Label Label5 
         Alignment       =   1  'Right Justify
         Caption         =   "Reply"
         Height          =   195
         Left            =   120
         TabIndex        =   76
         Top             =   420
         Width           =   1095
      End
   End
   Begin VB.Frame fraGoMap 
      Height          =   1935
      Left            =   60
      TabIndex        =   64
      Top             =   3420
      Width           =   5715
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   9
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   71
         Top             =   1260
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   9
         ItemData        =   "Am_Statement.frx":001C
         Left            =   1260
         List            =   "Am_Statement.frx":001E
         Style           =   2  'Dropdown List
         TabIndex        =   70
         Top             =   1260
         Width           =   1695
      End
      Begin VB.TextBox txtGoMap 
         Height          =   315
         Left            =   3000
         ScrollBars      =   2  'Vertical
         TabIndex        =   67
         Text            =   "world000.map"
         Top             =   360
         Width           =   1095
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   8
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   66
         Top             =   840
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   8
         ItemData        =   "Am_Statement.frx":0020
         Left            =   1260
         List            =   "Am_Statement.frx":0022
         Style           =   2  'Dropdown List
         TabIndex        =   65
         Top             =   840
         Width           =   1695
      End
      Begin VB.Label lblGoMap 
         Alignment       =   1  'Right Justify
         Caption         =   "AtY"
         Height          =   195
         Index           =   2
         Left            =   120
         TabIndex        =   72
         Top             =   1320
         Width           =   1095
      End
      Begin VB.Label lblGoMap 
         Alignment       =   1  'Right Justify
         Caption         =   "AtX"
         Height          =   195
         Index           =   1
         Left            =   120
         TabIndex        =   69
         Top             =   900
         Width           =   1095
      End
      Begin VB.Label lblGoMap 
         Alignment       =   1  'Right Justify
         Caption         =   "Map Name"
         Height          =   195
         Index           =   0
         Left            =   1860
         TabIndex        =   68
         Top             =   420
         Width           =   1095
      End
   End
   Begin VB.Frame fraEvent 
      Height          =   1935
      Left            =   60
      TabIndex        =   15
      Top             =   3420
      Width           =   5715
      Begin VB.CheckBox chkTrap 
         Alignment       =   1  'Right Justify
         Caption         =   "Trap Event?"
         Height          =   195
         Left            =   3900
         TabIndex        =   27
         Top             =   840
         Width           =   1215
      End
      Begin VB.TextBox txtByte 
         Height          =   285
         Index           =   2
         Left            =   3240
         MaxLength       =   3
         TabIndex        =   24
         Text            =   "255"
         Top             =   780
         Width           =   390
      End
      Begin VB.TextBox txtByte 
         Height          =   285
         Index           =   1
         Left            =   2580
         MaxLength       =   3
         TabIndex        =   23
         Text            =   "255"
         Top             =   780
         Width           =   390
      End
      Begin VB.TextBox txtByte 
         Height          =   285
         Index           =   0
         Left            =   1920
         MaxLength       =   3
         TabIndex        =   22
         Text            =   "255"
         Top             =   780
         Width           =   390
      End
      Begin VB.TextBox txtCharges 
         Height          =   285
         Left            =   4740
         MaxLength       =   3
         TabIndex        =   19
         Text            =   "255"
         Top             =   375
         Width           =   390
      End
      Begin VB.ComboBox cmbTrigger 
         Appearance      =   0  'Flat
         Height          =   315
         ItemData        =   "Am_Statement.frx":0024
         Left            =   1500
         List            =   "Am_Statement.frx":0026
         Style           =   2  'Dropdown List
         TabIndex        =   16
         Top             =   360
         Width           =   2475
      End
      Begin VB.Label Label2 
         Alignment       =   1  'Right Justify
         Caption         =   "C"
         Height          =   195
         Index           =   5
         Left            =   3000
         TabIndex        =   26
         Top             =   840
         Width           =   195
      End
      Begin VB.Label Label2 
         Alignment       =   1  'Right Justify
         Caption         =   "B"
         Height          =   195
         Index           =   4
         Left            =   2340
         TabIndex        =   25
         Top             =   840
         Width           =   195
      End
      Begin VB.Label Label2 
         Alignment       =   1  'Right Justify
         Caption         =   "A"
         Height          =   195
         Index           =   3
         Left            =   1680
         TabIndex        =   21
         Top             =   840
         Width           =   195
      End
      Begin VB.Label Label2 
         Alignment       =   1  'Right Justify
         Caption         =   "Static Bytes"
         Height          =   195
         Index           =   2
         Left            =   600
         TabIndex        =   20
         Top             =   840
         Width           =   855
      End
      Begin VB.Label Label2 
         Alignment       =   1  'Right Justify
         Caption         =   "Charges"
         Height          =   195
         Index           =   1
         Left            =   4020
         TabIndex        =   18
         Top             =   420
         Width           =   675
      End
      Begin VB.Label Label2 
         Alignment       =   1  'Right Justify
         Caption         =   "Triggered By"
         Height          =   195
         Index           =   0
         Left            =   540
         TabIndex        =   17
         Top             =   420
         Width           =   915
      End
   End
   Begin VB.Frame fraExit 
      Height          =   1935
      Left            =   60
      TabIndex        =   49
      Top             =   3420
      Width           =   5715
      Begin VB.ComboBox cmbExit 
         Appearance      =   0  'Flat
         Height          =   315
         ItemData        =   "Am_Statement.frx":0028
         Left            =   2160
         List            =   "Am_Statement.frx":002A
         Style           =   2  'Dropdown List
         TabIndex        =   51
         Top             =   360
         Width           =   1695
      End
      Begin VB.Label lblExit 
         Alignment       =   1  'Right Justify
         Caption         =   "Exit"
         Height          =   195
         Left            =   1020
         TabIndex        =   50
         Top             =   420
         Width           =   1095
      End
   End
   Begin VB.Frame fraGoto 
      Height          =   1935
      Left            =   60
      TabIndex        =   33
      Top             =   3420
      Width           =   5715
      Begin VB.CheckBox chkReturn 
         Alignment       =   1  'Right Justify
         Caption         =   "Return?"
         Height          =   255
         Left            =   2400
         TabIndex        =   37
         Top             =   900
         Width           =   975
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   2
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   35
         Top             =   360
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   2
         ItemData        =   "Am_Statement.frx":002C
         Left            =   1260
         List            =   "Am_Statement.frx":002E
         Style           =   2  'Dropdown List
         TabIndex        =   34
         Top             =   360
         Width           =   1695
      End
      Begin VB.Label lblGoto 
         Alignment       =   1  'Right Justify
         Caption         =   "Goto"
         Height          =   195
         Left            =   120
         TabIndex        =   36
         Top             =   420
         Width           =   1095
      End
   End
   Begin VB.Frame fraPut 
      Height          =   1935
      Left            =   60
      TabIndex        =   38
      Top             =   3420
      Width           =   5715
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   5
         Left            =   1260
         Style           =   2  'Dropdown List
         TabIndex        =   46
         Top             =   1080
         Width           =   1695
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   5
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   45
         Top             =   1080
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   4
         Left            =   1260
         Style           =   2  'Dropdown List
         TabIndex        =   43
         Top             =   720
         Width           =   1695
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   4
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   42
         Top             =   720
         Width           =   2535
      End
      Begin VB.ComboBox cmbOp 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   1
         Left            =   180
         Style           =   2  'Dropdown List
         TabIndex        =   41
         Top             =   720
         Width           =   1035
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   3
         ItemData        =   "Am_Statement.frx":0030
         Left            =   1260
         List            =   "Am_Statement.frx":0032
         Style           =   2  'Dropdown List
         TabIndex        =   40
         Top             =   360
         Width           =   1695
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   3
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   39
         Top             =   360
         Width           =   2535
      End
      Begin VB.Label Label4 
         Alignment       =   1  'Right Justify
         Caption         =   "Into"
         Height          =   195
         Left            =   120
         TabIndex        =   47
         Top             =   1140
         Width           =   1095
      End
      Begin VB.Label Label3 
         Alignment       =   1  'Right Justify
         Caption         =   "Put"
         Height          =   195
         Left            =   120
         TabIndex        =   44
         Top             =   420
         Width           =   1095
      End
   End
   Begin VB.Frame fraLoop 
      Height          =   1935
      Left            =   60
      TabIndex        =   30
      Top             =   3420
      Width           =   5715
      Begin VB.ComboBox cmbLoop 
         Height          =   315
         Left            =   1440
         Style           =   2  'Dropdown List
         TabIndex        =   31
         Top             =   420
         Width           =   3195
      End
      Begin VB.Label lblLoop 
         Alignment       =   1  'Right Justify
         Caption         =   "Loop"
         Height          =   195
         Left            =   720
         TabIndex        =   32
         Top             =   480
         Width           =   675
      End
   End
   Begin VB.CommandButton btnUpdate 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Update"
      Height          =   315
      Left            =   5880
      TabIndex        =   48
      Top             =   2760
      Width           =   1095
   End
   Begin VB.ComboBox cmbStatement 
      Height          =   315
      Left            =   900
      Style           =   2  'Dropdown List
      TabIndex        =   13
      Top             =   3120
      Width           =   2115
   End
   Begin VB.CommandButton btnDelete 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Delete"
      Height          =   315
      Left            =   5880
      TabIndex        =   11
      Top             =   2160
      Width           =   1095
   End
   Begin VB.CommandButton btnInsert 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Insert"
      Height          =   315
      Left            =   5880
      TabIndex        =   10
      Top             =   1740
      Width           =   1095
   End
   Begin VB.CommandButton btnHelp 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Help..."
      Height          =   315
      Left            =   5880
      TabIndex        =   9
      Top             =   1140
      Width           =   1095
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   5880
      TabIndex        =   2
      Top             =   540
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   5880
      TabIndex        =   1
      Top             =   120
      Width           =   1095
   End
   Begin VB.ListBox lstStatements 
      Height          =   2985
      Left            =   60
      TabIndex        =   0
      Top             =   60
      Width           =   5715
   End
   Begin VB.Frame fraLabel 
      Height          =   1935
      Left            =   60
      TabIndex        =   28
      Top             =   3420
      Width           =   5715
      Begin VB.Label lblLabel 
         Alignment       =   2  'Center
         Caption         =   "EndIf"
         Height          =   195
         Left            =   1680
         TabIndex        =   29
         Top             =   420
         Width           =   2175
      End
   End
   Begin VB.Frame fraIfText 
      Height          =   1935
      Left            =   60
      TabIndex        =   52
      Top             =   3420
      Width           =   5715
      Begin VB.TextBox txtIfText 
         Height          =   1095
         Left            =   1260
         MultiLine       =   -1  'True
         ScrollBars      =   2  'Vertical
         TabIndex        =   57
         Top             =   720
         Width           =   4275
      End
      Begin VB.ComboBox cmbVar 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   6
         Left            =   3000
         Style           =   2  'Dropdown List
         TabIndex        =   54
         Top             =   360
         Width           =   2535
      End
      Begin VB.ComboBox cmbContext 
         Appearance      =   0  'Flat
         Height          =   315
         Index           =   6
         ItemData        =   "Am_Statement.frx":0034
         Left            =   1260
         List            =   "Am_Statement.frx":0036
         Style           =   2  'Dropdown List
         TabIndex        =   53
         Top             =   360
         Width           =   1695
      End
      Begin VB.Label lblIfText 
         Alignment       =   1  'Right Justify
         Caption         =   "Like"
         Height          =   195
         Index           =   1
         Left            =   120
         TabIndex        =   56
         Top             =   765
         Width           =   1095
      End
      Begin VB.Label lblIfText 
         Alignment       =   1  'Right Justify
         Caption         =   "IfText"
         Height          =   195
         Index           =   0
         Left            =   120
         TabIndex        =   55
         Top             =   420
         Width           =   1095
      End
   End
   Begin VB.Label Label1 
      Alignment       =   1  'Right Justify
      Caption         =   "Statement"
      Height          =   195
      Left            =   60
      TabIndex        =   14
      Top             =   3180
      Width           =   795
   End
End
Attribute VB_Name = "frmEvent"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim EventName(255) As String
Dim VarContext(20) As String
Dim TotalContext As Integer
Dim TriggerType(50) As String
Dim VarOp(20) As String
Dim TotalOp As Integer
Dim VarVar(255) As String
Dim TotalVar As Integer
Dim StatementNow As Integer
Private Sub ChangeStatement()
    Dim c As Integer
    If Evt(StatementNow).Statement <> cmbStatement.ListIndex + 1 Then
        ' If did hold text, then erase text buffer
        Select Case Evt(StatementNow).Statement
            Case 17, 18, 19, 27, 28, 29, 30, 32, 34, 41, 45, 46, 47, 49, 51
                WipeText StatementNow
        End Select
        ' Wipe out all old references
        For c = 0 To 6
            Evt(StatementNow).B(c) = 0
        Next c
    End If
    Evt(StatementNow).Statement = cmbStatement.ListIndex + 1
    ShowStatement
End Sub

Private Sub DeleteStatementNow()
    Dim c As Integer, j As Integer
    ' Used later to select next statement
    j = lstStatements.ListIndex
    ' Delete the statement
    DeleteStatement StatementNow, 1
    ' Delete the item from the displayed list
    lstStatements.RemoveItem lstStatements.ListIndex
    If lstStatements.ListCount = 0 Then
        btnDelete.Enabled = False
        btnUpdate.Enabled = False
        cmbStatement.Enabled = False
        fraLabel.ZOrder 0
        lblLabel.Caption = ""
    Else
        If j = lstStatements.ListCount Then
            j = j - 1
        End If
        lstStatements.ListIndex = j
    End If
End Sub

Private Sub InsertNew()
    Dim StmtToInsert As StatementType
    ' If no statements in the list yet, activate things
    If lstStatements.ListCount = 0 Then
        btnDelete.Enabled = True
        btnUpdate.Enabled = True
        cmbStatement.Enabled = True
        lstStatements.AddItem "Label Positive.0"
    Else
        lstStatements.AddItem "Label Positive.0", lstStatements.ListIndex
    End If
    ' Set up default Statement
    StmtToInsert.Statement = 1
    ' Insert statement
    StatementNow = InsertStatement(StmtToInsert, 1)
    lstStatements.ItemData(lstStatements.NewIndex) = StatementNow
    ' Link previous statement to inserted statement
    If lstStatements.NewIndex > 0 Then
        Evt(lstStatements.ItemData(lstStatements.NewIndex - 1)).Next = StatementNow
    End If
    If lstStatements.ListCount > 1 Then
        Evt(StatementNow).Next = lstStatements.ItemData(lstStatements.NewIndex + 1)
    End If
    ' Set list to highlight inserted statement
    lstStatements.ListIndex = lstStatements.NewIndex
    ShowStatement
End Sub

Private Sub ListStatements()
    Dim c As Integer, LastEvt As Integer
    If StartEvent > 0 Then
        c = StartEvent
        Do
            lstStatements.AddItem EventName(Evt(c).Statement)
            lstStatements.ItemData(lstStatements.NewIndex) = c
            lstStatements.ListIndex = lstStatements.NewIndex
            StatementNow = c
            ShowStatement
            LastEvt = c
            c = Evt(LastEvt).Next
        Loop Until c = LastEvt
        lstStatements.ListIndex = 0
    Else
        btnDelete.Enabled = False
        btnUpdate.Enabled = False
        cmbStatement.Enabled = False
        fraLabel.ZOrder 0
        lblLabel.Caption = ""
    End If
End Sub

Private Sub InitGame()
    Dim c As Integer, j As Integer, k As Integer
    Screen.MousePointer = 11
    ' Load and Setup Statement names
    j = modBD.SetUpEventType(EventName)
    For c = 1 To j
        cmbStatement.AddItem EventName(c)
    Next c
    ' Load and Setup Trigger Types
    j = modBD.SetUpTriggerType(TriggerType)
    For c = 0 To j
        cmbTrigger.AddItem TriggerType(c)
    Next c
    ' Load and Setup Operators
    TotalOp = modBD.SetUpOp(VarOp)
    For j = 0 To 1
        For c = 0 To TotalOp
            cmbOp(j).AddItem VarOp(c)
        Next c
    Next j
    ' Load and Setup Contexts
    TotalContext = modBD.SetUpVarContext(VarContext)
    For j = 0 To 11
        For c = 0 To TotalContext
            cmbContext(j).AddItem VarContext(c)
        Next c
    Next j
    ' Load and Setup Loop
    cmbLoop.AddItem "MyItems Into ItemPartyFoe"
    cmbLoop.AddItem "CharFoeItems Into ItemPartyFoe"
    cmbLoop.AddItem "PartyItems Into ItemPartyFoe"
    cmbLoop.AddItem "PartyMembers Into CharFoe"
    cmbLoop.AddItem "MonsFoeItems Into ItemTileFoe"
    cmbLoop.AddItem "MonstersInSightItems Into ItemTileFoe"
    cmbLoop.AddItem "MonstersInSight Into MonsFoe"
    cmbLoop.AddItem "TileItems Into ItemTileFoe"
    ' Load and Setup Exit
    cmbExit.AddItem "Event"
    cmbExit.AddItem "Loop"
    cmbExit.AddItem "Abort"
    cmbExit.AddItem "Return"
    ' Load and Setup DialogReply
    cmbReplyStyle.AddItem "TextOnly"
    cmbReplyStyle.AddItem "Number"
    cmbReplyStyle.AddItem "String"
    cmbReplyStyle.AddItem "Topic"
    cmbReplyStyle.AddItem "PCItems"
    cmbReplyStyle.AddItem "MonsItems"
    ' Load and Setup Spell Book
    ' Mortal
    cmbSpellBook.AddItem "Life"
    cmbSpellBook.AddItem "Death"
    cmbSpellBook.AddItem "Elements"
    ' Mental
    cmbSpellBook.AddItem "Knowledge"
    cmbSpellBook.AddItem "Enchant"
    cmbSpellBook.AddItem "Illusions"
    ' Magical
    cmbSpellBook.AddItem "Protect"
    cmbSpellBook.AddItem "Magic"
    cmbSpellBook.AddItem "Energy"
    ' Mysterious
    cmbSpellBook.AddItem "Runes"
    cmbSpellBook.AddItem "Alchemy"
    cmbSpellBook.AddItem "Time"
    ' Load and Setup Spell Cost
    For c = 0 To 255
        cmbSpellCost.AddItem Format(c, "##0")
    Next c
    ' Show list of statements
    ListStatements
    Screen.MousePointer = 0
End Sub

Private Sub ShowStatement()
    Dim c As Integer, Text As String
    Select Case Evt(StatementNow).Statement
        Case 0  ' Empty
        Case 1  ' Label
            lblStatement.Caption = "Label"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).Visible = False
            cmbContext(1).Visible = False
            cmbVar(1).Visible = False
            Text = "Label " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraIf.ZOrder 0
        Case 2  ' If
            lblStatement.Caption = "If"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).ListIndex = Evt(StatementNow).B(2)
            cmbOp(0).Visible = True
            cmbContext(1).ListIndex = Evt(StatementNow).B(3)
            cmbContext(1).Visible = True
            cmbVar(1).Visible = True
            cmbVar(1).ListIndex = Evt(StatementNow).B(4)
            Text = "If " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp(0).List(cmbOp(0).ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraIf.ZOrder 0
        Case 3  ' Else
            lblLabel.Caption = "Else"
            Text = "Else"
            fraLabel.ZOrder 0
        Case 4  ' ElseIF
            lblStatement.Caption = "ElseIf"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).ListIndex = Evt(StatementNow).B(2)
            cmbOp(0).Visible = True
            cmbContext(1).ListIndex = Evt(StatementNow).B(3)
            cmbContext(1).Visible = True
            cmbVar(1).Visible = True
            cmbVar(1).ListIndex = Evt(StatementNow).B(4)
            Text = "ElseIf " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp(0).List(cmbOp(0).ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraIf.ZOrder 0
        Case 5  ' And
            lblStatement.Caption = "And"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).ListIndex = Evt(StatementNow).B(2)
            cmbOp(0).Visible = True
            cmbContext(1).ListIndex = Evt(StatementNow).B(3)
            cmbContext(1).Visible = True
            cmbVar(1).Visible = True
            cmbVar(1).ListIndex = Evt(StatementNow).B(4)
            Text = "And " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp(0).List(cmbOp(0).ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraIf.ZOrder 0
        Case 6  ' Or
            lblStatement.Caption = "Or"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).ListIndex = Evt(StatementNow).B(2)
            cmbOp(0).Visible = True
            cmbContext(1).ListIndex = Evt(StatementNow).B(3)
            cmbContext(1).Visible = True
            cmbVar(1).Visible = True
            cmbVar(1).ListIndex = Evt(StatementNow).B(4)
            Text = "Or " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp(0).List(cmbOp(0).ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraIf.ZOrder 0
        Case 7  ' EndIf
            lblLabel.Caption = "EndIf"
            Text = "EndIf"
            fraLabel.ZOrder 0
        Case 8  ' While
            lblStatement.Caption = "While"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).ListIndex = Evt(StatementNow).B(2)
            cmbOp(0).Visible = True
            cmbContext(1).ListIndex = Evt(StatementNow).B(3)
            cmbContext(1).Visible = True
            cmbVar(1).Visible = True
            cmbVar(1).ListIndex = Evt(StatementNow).B(4)
            Text = "While " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp(0).List(cmbOp(0).ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraIf.ZOrder 0
        Case 9  ' Loop
            lblLoop.Caption = "Loop"
            cmbLoop.ListIndex = Evt(StatementNow).B(0)
            Text = "Loop " & cmbLoop.List(cmbLoop.ListIndex)
            fraLoop.ZOrder 0
        Case 10  ' EndLoop
            lblLabel.Caption = "EndLoop"
            Text = "EndLoop"
            fraLabel.ZOrder 0
        Case 11 ' Goto
            lblGoto.Caption = "Goto"
            chkReturn.Caption = "Return?"
            cmbContext(2).ListIndex = Evt(StatementNow).B(0)
            cmbVar(2).ListIndex = Evt(StatementNow).B(1)
            chkReturn.Value = Evt(StatementNow).B(2)
            Text = "Goto " & cmbContext(2).List(cmbContext(2).ListIndex) & _
                "." & cmbVar(2).List(cmbVar(2).ListIndex)
            If chkReturn.Value = 1 Then
                Text = Text & " Return"
            End If
            fraGoto.ZOrder 0
        Case 12 ' Put
            cmbContext(3).ListIndex = Evt(StatementNow).B(0)
            cmbVar(3).ListIndex = Evt(StatementNow).B(1)
            cmbOp(1).ListIndex = Evt(StatementNow).B(2)
            cmbContext(4).ListIndex = Evt(StatementNow).B(3)
            cmbVar(4).ListIndex = Evt(StatementNow).B(4)
            cmbContext(5).ListIndex = Evt(StatementNow).B(5)
            cmbVar(5).ListIndex = Evt(StatementNow).B(6)
            Text = "Put " & cmbContext(3).List(cmbContext(3).ListIndex) & "." & _
                cmbVar(3).List(cmbVar(3).ListIndex) & " " & _
                cmbOp(1).List(cmbOp(1).ListIndex) & " " & _
                cmbContext(4).List(cmbContext(4).ListIndex) & "." & _
                cmbVar(4).List(cmbVar(4).ListIndex) & " Into " & _
                cmbContext(5).List(cmbContext(5).ListIndex) & "." & _
                cmbVar(5).List(cmbVar(5).ListIndex)
            fraPut.ZOrder 0
        Case 13 ' Select
            lblStatement.Caption = "Select"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).Visible = False
            cmbContext(1).Visible = False
            cmbVar(1).Visible = False
            Text = "Select " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraIf.ZOrder 0
        Case 14 ' Case
            lblStatement.Caption = "Case"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).Visible = False
            cmbContext(1).Visible = False
            cmbVar(1).Visible = False
            Text = "Case " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraIf.ZOrder 0
        Case 15  ' EndSelect
            lblLabel.Caption = "EndSelect"
            Text = "EndSelect"
            fraLabel.ZOrder 0
        Case 16  ' Exit
            cmbExit.ListIndex = Evt(StatementNow).B(0)
            Text = "Exit " & cmbExit.List(cmbExit.ListIndex)
            fraExit.ZOrder 0
        Case 17  ' IfText
            cmbContext(6).ListIndex = Evt(StatementNow).B(0)
            cmbVar(6).ListIndex = Evt(StatementNow).B(1)
            txtIfText.Text = ExtractText(StatementNow)
            Text = "IfText " & cmbContext(6).List(cmbContext(6).ListIndex) & _
                "." & cmbVar(6).List(cmbVar(6).ListIndex) & " Like '" & _
                Left(txtIfText.Text, 40) & "...'"
            fraIfText.ZOrder 0
        Case 18  ' CopyText
            lblCopyText.Caption = "CopyText"
            cmbContext(7).ListIndex = Evt(StatementNow).B(0)
            cmbContext(7).Enabled = True
            cmbVar(7).ListIndex = Evt(StatementNow).B(1)
            cmbVar(7).Enabled = True
            txtCopyText.Text = ExtractText(StatementNow)
            Text = "CopyText " & Left(txtCopyText.Text, 40) & "...' Into " & _
                cmbContext(7).List(cmbContext(7).ListIndex) & _
                "." & cmbVar(7).List(cmbVar(7).ListIndex)
            fraCopyText.ZOrder 0
        Case 19  ' ShowText
            lblCopyText.Caption = "ShowText"
            txtCopyText.Text = ExtractText(StatementNow)
            cmbContext(7).Enabled = False
            cmbVar(7).Enabled = False
            Text = "ShowText '" & Left(txtCopyText.Text, 40) & "...'"
            fraCopyText.ZOrder 0
        Case 20  ' CopyMonster
            lblStatement.Caption = "CopyMonster"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).Visible = False
            cmbContext(1).Visible = False
            cmbVar(1).Visible = False
            Text = "CopyMonster " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraIf.ZOrder 0
        Case 21  ' CopyItem
            lblStatement.Caption = "CopyItem"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).Visible = False
            cmbContext(1).Visible = False
            cmbVar(1).Visible = False
            Text = "CopyItem " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraIf.ZOrder 0
        Case 22  ' TargetCharFoe
            lblLabel.Caption = "TargetCharFoe"
            Text = "TargetCharFoe"
            fraLabel.ZOrder 0
        Case 23  ' TargetMonsFoe
            lblLabel.Caption = "TargetMonsFoe"
            Text = "TargetMonsFoe"
            fraLabel.ZOrder 0
        Case 24  ' TargetItemTileFoe
            lblLabel.Caption = "TargetItemTileFoe"
            Text = "TargetItemTileFoe"
            fraLabel.ZOrder 0
        Case 25  ' TargetItemPartyFoe
            lblLabel.Caption = "TargetItemPartyFoe"
            Text = "TargetItemPartyFoe"
            fraLabel.ZOrder 0
        Case 26  ' TargetMyItem
            lblLabel.Caption = "TargetMyItem"
            Text = "TargetMyItem"
            fraLabel.ZOrder 0
        Case 27  ' AskYesNo
            lblCopyText.Caption = "AskYesNo"
            cmbContext(7).ListIndex = Evt(StatementNow).B(0)
            cmbContext(7).Enabled = True
            cmbVar(7).ListIndex = Evt(StatementNow).B(1)
            cmbVar(7).Enabled = True
            txtCopyText.Text = ExtractText(StatementNow)
            Text = "AskYesNo " & Left(txtCopyText.Text, 40) & "...' Into " & _
                cmbContext(7).List(cmbContext(7).ListIndex) & _
                "." & cmbVar(7).List(cmbVar(7).ListIndex)
            fraCopyText.ZOrder 0
        Case 28  ' AskQuestion
            lblCopyText.Caption = "AskYesNo"
            cmbContext(7).ListIndex = Evt(StatementNow).B(0)
            cmbContext(7).Enabled = True
            cmbVar(7).ListIndex = Evt(StatementNow).B(1)
            cmbVar(7).Enabled = True
            txtCopyText.Text = ExtractText(StatementNow)
            Text = "AskYesNo " & Left(txtCopyText.Text, 40) & "...' Into " & _
                cmbContext(7).List(cmbContext(7).ListIndex) & _
                "." & cmbVar(7).List(cmbVar(7).ListIndex)
            fraCopyText.ZOrder 0
        Case 29  ' EnterNumber
            lblCopyText.Caption = "EnterNumber"
            cmbContext(7).ListIndex = Evt(StatementNow).B(0)
            cmbContext(7).Enabled = True
            cmbVar(7).ListIndex = Evt(StatementNow).B(1)
            cmbVar(7).Enabled = True
            txtCopyText.Text = ExtractText(StatementNow)
            Text = "EnterNumber " & Left(txtCopyText.Text, 40) & "...' Into " & _
                cmbContext(7).List(cmbContext(7).ListIndex) & _
                "." & cmbVar(7).List(cmbVar(7).ListIndex)
            fraCopyText.ZOrder 0
        Case 30  ' PlaySound
            lblCopyText.Caption = "PlaySound"
            txtCopyText.Text = ExtractText(StatementNow)
            cmbContext(7).Enabled = False
            cmbVar(7).Enabled = False
            Text = "PlaySound " & Left(txtCopyText.Text, 40) & "...'"
            fraCopyText.ZOrder 0
        Case 31  ' MoveParty
        Case 32  ' ShowPicture
            lblCopyText.Caption = "ShowPicture"
            txtCopyText.Text = ExtractText(StatementNow)
            cmbContext(7).Enabled = False
            cmbVar(7).Enabled = False
            Text = "ShowPicture " & Left(txtCopyText.Text, 40) & "...'"
            fraCopyText.ZOrder 0
        Case 33  ' TakeItem
            lblGoto.Caption = "TakeItem"
            chkReturn.Caption = "Destroy?"
            cmbContext(2).ListIndex = Evt(StatementNow).B(0)
            cmbVar(2).ListIndex = Evt(StatementNow).B(1)
            chkReturn.Value = Evt(StatementNow).B(2)
            Text = "TakeItem " & cmbContext(2).List(cmbContext(2).ListIndex) & _
                "." & cmbVar(2).List(cmbVar(2).ListIndex)
            If chkReturn.Value = 1 Then
                Text = Text & " Destroy"
            Else
                Text = Text & " Drop"
            End If
            fraGoto.ZOrder 0
        Case 34  ' EnterText
            lblCopyText.Caption = "EnterText"
            cmbContext(7).ListIndex = Evt(StatementNow).B(0)
            cmbVar(7).ListIndex = Evt(StatementNow).B(1)
            txtCopyText.Text = ExtractText(StatementNow)
            Text = "EnterText " & Left(txtCopyText.Text, 40) & "...' Into " & _
                cmbContext(7).List(cmbContext(7).ListIndex) & _
                "." & cmbVar(7).List(cmbVar(7).ListIndex)
            fraCopyText.ZOrder 0
        Case 35  ' CopyEvent
        Case 36  ' DiceRoll
        Case 37  ' ChangeTile
        Case 38  ' Building
        Case 39  ' EndEventPackage
            lblLabel.Caption = "EndEvent"
            Text = "EndEvent"
            fraLabel.ZOrder 0
        Case 40  ' Event
            cmbTrigger.ListIndex = Evt(StatementNow).B(0)
            txtCharges.Text = Trim$(Format(Evt(StatementNow).B(1), "##0"))
            For c = 0 To 2
                txtByte(c).Text = Trim$(Format(Evt(StatementNow).B(2 + c), "##0"))
            Next c
            chkTrap.Value = Evt(StatementNow).B(5)
            Text = "Event " & cmbTrigger.List(cmbTrigger.ListIndex) & " Charges=" & _
                txtCharges.Text & " ByteA=" & txtByte(0).Text & " ByteB=" & _
                txtByte(1).Text & " ByteC=" & txtByte(2).Text
            If chkTrap.Value = 1 Then
                Text = Text & " Trapped"
            End If
            fraEvent.ZOrder 0
        Case 41 ' ShowMessage
            lblCopyText.Caption = "ShowMessage"
            txtCopyText.Text = ExtractText(StatementNow)
            cmbContext(7).Enabled = False
            cmbVar(7).Enabled = False
            Text = "ShowMessage '" & Left(txtCopyText.Text, 40) & "...'"
            fraCopyText.ZOrder 0
        Case 42 ' CloseText
            lblLabel.Caption = "CloseText"
            Text = "CloseText"
            fraLabel.ZOrder 0
        Case 45 ' GoMap
            cmbContext(8).ListIndex = Evt(StatementNow).B(0)
            cmbVar(8).ListIndex = Evt(StatementNow).B(1)
            cmbContext(9).ListIndex = Evt(StatementNow).B(3)
            cmbVar(9).ListIndex = Evt(StatementNow).B(4)
            txtGoMap.Text = Trim(Left(ExtractText(StatementNow), 12))
            Text = "GoMap " & txtGoMap.Text & " AtX = " & _
                cmbContext(8).List(cmbContext(8).ListIndex) & "." & _
                cmbVar(8).List(cmbVar(8).ListIndex) & " AtY = " & _
                cmbContext(9).List(cmbContext(9).ListIndex) & "." & _
                cmbVar(9).List(cmbVar(9).ListIndex)
            fraGoMap.ZOrder 0
        Case 46 ' OpenDialog
            lblCopyText.Caption = "OpenDialog"
            cmbContext(7).ListIndex = Evt(StatementNow).B(0)
            cmbContext(7).Enabled = True
            cmbVar(7).ListIndex = Evt(StatementNow).B(1)
            cmbVar(7).Enabled = True
            txtCopyText.Text = ExtractText(StatementNow)
            Text = "OpenDialog Monster " & _
                cmbContext(7).List(cmbContext(7).ListIndex) & _
                "." & cmbVar(7).List(cmbVar(7).ListIndex) & _
                " Says '" & Left(txtCopyText.Text, 40) & "...'"
            fraCopyText.ZOrder 0
        Case 47 ' ReplyDialog
            cmbReplyStyle.ListIndex = Evt(StatementNow).B(0)
            txtReply.Text = ExtractText(StatementNow)
            Text = "ReplyDialog " & _
                cmbReplyStyle.List(cmbReplyStyle.ListIndex) & " '" & _
                Left(txtReply.Text, 40) & "...'"
            fraReply.ZOrder 0
        Case 48 ' GetReplyInto
            lblStatement.Caption = "GetReplyInto"
            cmbContext(0).ListIndex = Evt(StatementNow).B(0)
            cmbVar(0).ListIndex = Evt(StatementNow).B(1)
            cmbOp(0).Visible = False
            cmbContext(1).ListIndex = Evt(StatementNow).B(3)
            cmbVar(1).ListIndex = Evt(StatementNow).B(4)
            cmbContext(1).Visible = True
            cmbVar(1).Visible = True
            Text = "GetReplyInto " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " SelectInto " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraIf.ZOrder 0
        Case 49 ' SellItems
            lblSell(0).Caption = "Monster"
            cmbContext(10).ListIndex = Evt(StatementNow).B(0)
            cmbContext(10).Enabled = True
            cmbVar(10).ListIndex = Evt(StatementNow).B(1)
            cmbVar(10).Enabled = True
            lblSell(1).Caption = "Haggle Text"
            txtSell.Text = ExtractText(StatementNow)
            lblSell(2).Caption = "Haggle Rate"
            lblSell(2).Visible = True
            cmbContext(11).ListIndex = Evt(StatementNow).B(3)
            cmbContext(11).Enabled = True
            cmbContext(11).Visible = True
            cmbVar(11).ListIndex = Evt(StatementNow).B(4)
            cmbVar(11).Enabled = True
            cmbVar(11).Visible = True
            Text = "SellItems Monster " & _
                cmbContext(10).List(cmbContext(10).ListIndex) & _
                "." & cmbVar(10).List(cmbVar(10).ListIndex) & _
                " Haggle '" & Left(txtSell.Text, 40) & "...' Rate " & _
                cmbContext(11).List(cmbContext(11).ListIndex) & _
                "." & cmbVar(11).List(cmbVar(11).ListIndex)
            fraSell.ZOrder 0
        Case 50 ' BuyItems
        Case 51 ' SellSpells
            lblSell(0).Caption = "Monster"
            cmbContext(10).ListIndex = Evt(StatementNow).B(0)
            cmbContext(10).Enabled = True
            cmbVar(10).ListIndex = Evt(StatementNow).B(1)
            cmbVar(10).Enabled = True
            lblSell(1).Caption = "Introduction"
            txtSell.Text = ExtractText(StatementNow)
            lblSell(2).Visible = False
            cmbVar(11).Visible = False
            Text = "SellSpells Monster " & _
                cmbContext(10).List(cmbContext(10).ListIndex) & _
                "." & cmbVar(10).List(cmbVar(10).ListIndex) & _
                " Intro '" & Left(txtSell.Text, 40) & "...'"
            fraSell.ZOrder 0
        Case 52 ' SpellType
            cmbSpellBook.ListIndex = Evt(StatementNow).B(0)
            cmbSpellCost.ListIndex = Evt(StatementNow).B(1)
            txtSpell.Text = ExtractText(StatementNow)
            Text = "SpellType Book=" & cmbSpellBook.List(cmbSpellBook.ListIndex) & _
                "Cost=" & cmbSpellCost.List(cmbSpellCost.ListIndex) & _
                " '" & Left(txtSpell.Text, 40) & "...'"
            fraSpell.ZOrder 0
    End Select
    If lstStatements.List(lstStatements.ListIndex) <> Text Then
        lstStatements.List(lstStatements.ListIndex) = Text
    End If
End Sub

Private Sub btnDelete_Click()
    DeleteStatementNow
End Sub

Private Sub btnInsert_Click()
    InsertNew
End Sub

Private Sub btnOK_Click()
    If lstStatements.ListCount > 0 Then
        StartEvent = lstStatements.ItemData(0)
    Else
        StartEvent = 0
    End If
    Unload frmEvent
End Sub

Private Sub btnUpdate_Click()
    ShowStatement
End Sub

Private Sub chkReturn_Click()
    Evt(StatementNow).B(2) = chkReturn.Value
End Sub

Private Sub chkTrap_Click()
    Evt(StatementNow).B(5) = chkTrap.Value
End Sub


Private Sub cmbContext_Click(Index As Integer)
    Dim c As Integer
    ' Set up vars based on Context selected
    TotalVar = SetUpVarList(cmbContext(Index).ListIndex, VarVar)
    cmbVar(Index).Clear
    For c = 0 To TotalVar
        cmbVar(Index).AddItem VarVar(c)
    Next c
    ' Set Evt() based on selected Context, Var based on Evt()
    Select Case Index
        Case 0, 2, 3, 6, 7, 8, 10
            Evt(StatementNow).B(0) = cmbContext(Index).ListIndex
            cmbVar(Index).ListIndex = Evt(StatementNow).B(1)
        Case 1, 4, 9, 11
            Evt(StatementNow).B(3) = cmbContext(Index).ListIndex
            cmbVar(Index).ListIndex = Evt(StatementNow).B(4)
        Case 5
            Evt(StatementNow).B(5) = cmbContext(Index).ListIndex
            cmbVar(Index).ListIndex = Evt(StatementNow).B(6)
    End Select
End Sub


Private Sub cmbExit_Click()
    Evt(StatementNow).B(0) = cmbExit.ListIndex
End Sub


Private Sub cmbLoop_Click()
    Evt(StatementNow).B(0) = cmbLoop.ListIndex
End Sub

Private Sub cmbOp_Click(Index As Integer)
    Evt(StatementNow).B(2) = cmbOp(Index).ListIndex
End Sub

Private Sub cmbReplyStyle_Click()
    Evt(StatementNow).B(0) = cmbReplyStyle.ListIndex
End Sub

Private Sub cmbSpellBook_Click()
    Evt(StatementNow).B(0) = cmbSpellBook.ListIndex
End Sub

Private Sub cmbSpellCost_Click()
    Evt(StatementNow).B(1) = cmbSpellCost.ListIndex
End Sub

Private Sub cmbStatement_Click()
    ChangeStatement
End Sub

Private Sub cmbTrigger_Click()
    Evt(StatementNow).B(0) = cmbTrigger.ListIndex
End Sub


Private Sub cmbVar_Click(Index As Integer)
    Select Case Index
        Case 0, 2, 3, 6, 7, 8, 10
            Evt(StatementNow).B(1) = cmbVar(Index).ListIndex
        Case 1, 4, 9, 11
            Evt(StatementNow).B(4) = cmbVar(Index).ListIndex
        Case 5
            Evt(StatementNow).B(6) = cmbVar(Index).ListIndex
    End Select
End Sub

Private Sub Form_Load()
    InitGame
End Sub


Private Sub lstStatements_Click()
    StatementNow = lstStatements.ItemData(lstStatements.ListIndex)
    ShowStatement
    cmbStatement.ListIndex = Evt(StatementNow).Statement - 1
End Sub


Private Sub txtByte_LostFocus(Index As Integer)
    Evt(StatementNow).B(2 + Index) = CByte(txtByte(Index).Text)
End Sub

Private Sub txtCharges_LostFocus()
    Evt(StatementNow).B(1) = CByte(txtCharges.Text)
End Sub

Private Sub txtCopyText_LostFocus()
    ReplaceText StatementNow, txtCopyText.Text, 1
End Sub

Private Sub txtGoMap_LostFocus()
    ReplaceText StatementNow, txtGoMap.Text, 1
End Sub

Private Sub txtIfText_LostFocus()
    ReplaceText StatementNow, txtIfText.Text, 1
End Sub

Private Sub txtReply_LostFocus()
    ReplaceText StatementNow, txtReply.Text, 1
End Sub

Private Sub txtSell_LostFocus()
    ReplaceText StatementNow, txtSell.Text, 1
End Sub

Private Sub txtSpell_Change()
    ReplaceText StatementNow, txtSpell.Text, 1
End Sub
