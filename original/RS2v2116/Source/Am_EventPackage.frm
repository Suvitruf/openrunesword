VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmTriggerPropOld 
   Caption         =   "Trigger Properties"
   ClientHeight    =   4020
   ClientLeft      =   1125
   ClientTop       =   2565
   ClientWidth     =   5940
   LinkTopic       =   "Form1"
   MDIChild        =   -1  'True
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   268
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   396
   Begin VB.Frame fraTrigger 
      BorderStyle     =   0  'None
      Height          =   3015
      Index           =   0
      Left            =   165
      TabIndex        =   2
      Top             =   375
      Width           =   5595
      Begin VB.Frame fraDescription 
         Caption         =   "Description"
         Height          =   2835
         Left            =   0
         TabIndex        =   12
         Top             =   0
         Width           =   2595
         Begin VB.CheckBox chkStyle 
            Caption         =   "Is a Trap?"
            Height          =   195
            Index           =   1
            Left            =   1470
            TabIndex        =   131
            Top             =   240
            Width           =   1035
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Is a Skill?"
            Height          =   195
            Index           =   0
            Left            =   1470
            TabIndex        =   130
            Top             =   900
            Width           =   1005
         End
         Begin VB.TextBox txtName 
            Height          =   285
            Left            =   120
            MultiLine       =   -1  'True
            TabIndex        =   29
            Text            =   "Am_EventPackage.frx":0000
            Top             =   1140
            Width           =   2355
         End
         Begin VB.ComboBox cmbTriggerType 
            Height          =   315
            Left            =   120
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   14
            Top             =   480
            Width           =   2355
         End
         Begin VB.TextBox txtComments 
            Height          =   975
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   13
            Text            =   "Am_EventPackage.frx":0006
            Top             =   1740
            Width           =   2355
         End
         Begin VB.Label Label1 
            Caption         =   "Name"
            Height          =   195
            Index           =   7
            Left            =   120
            TabIndex        =   30
            Top             =   900
            Width           =   1215
         End
         Begin VB.Label Label2 
            Caption         =   "Event Timing"
            Height          =   195
            Left            =   120
            TabIndex        =   16
            Top             =   240
            Width           =   1335
         End
         Begin VB.Label Label1 
            Caption         =   "Comments"
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   15
            Top             =   1500
            Width           =   1215
         End
      End
      Begin VB.Frame fraStyle 
         Caption         =   "Class"
         Height          =   2100
         Left            =   2700
         TabIndex        =   6
         Top             =   735
         Width           =   2835
         Begin VB.CheckBox chkStyle 
            Caption         =   "Dreamer"
            Height          =   195
            Index           =   14
            Left            =   1845
            TabIndex        =   25
            Top             =   1455
            Width           =   900
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Lust"
            Height          =   195
            Index           =   13
            Left            =   1845
            TabIndex        =   24
            Top             =   1155
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Greed"
            Height          =   195
            Index           =   12
            Left            =   1845
            TabIndex        =   23
            Top             =   855
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Pride"
            Height          =   195
            Index           =   11
            Left            =   1845
            TabIndex        =   22
            Top             =   555
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Wrath"
            Height          =   195
            Index           =   10
            Left            =   960
            TabIndex        =   21
            Top             =   1440
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Revelry"
            Height          =   195
            Index           =   9
            Left            =   960
            TabIndex        =   20
            Top             =   1155
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Lunacy"
            Height          =   195
            Index           =   8
            Left            =   960
            TabIndex        =   19
            Top             =   855
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Magic"
            Height          =   195
            Index           =   6
            Left            =   960
            TabIndex        =   11
            Top             =   555
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Fear"
            Height          =   195
            Index           =   5
            Left            =   105
            TabIndex        =   10
            Top             =   1440
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Evil"
            Height          =   195
            Index           =   4
            Left            =   105
            TabIndex        =   9
            Top             =   1155
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Poison"
            Height          =   195
            Index           =   3
            Left            =   105
            TabIndex        =   8
            Top             =   855
            Width           =   855
         End
         Begin VB.CheckBox chkStyle 
            Caption         =   "Curse"
            Height          =   195
            Index           =   2
            Left            =   105
            TabIndex        =   7
            Top             =   555
            Width           =   855
         End
      End
      Begin VB.Frame fraVariables 
         Caption         =   "Duration"
         Height          =   675
         Left            =   2700
         TabIndex        =   3
         Top             =   0
         Width           =   2835
         Begin VB.ComboBox cmbLasting 
            Height          =   315
            Left            =   240
            Style           =   2  'Dropdown List
            TabIndex        =   135
            Top             =   240
            Width           =   1155
         End
         Begin VB.TextBox txtSkillPoints 
            Height          =   285
            Left            =   810
            MaxLength       =   5
            TabIndex        =   17
            Text            =   "99999"
            Top             =   255
            Visible         =   0   'False
            Width           =   555
         End
         Begin VB.TextBox txtTurns 
            Enabled         =   0   'False
            Height          =   285
            Left            =   1455
            MaxLength       =   3
            TabIndex        =   5
            Text            =   "255"
            Top             =   255
            Width           =   375
         End
         Begin VB.Label lblSkillPoints 
            Caption         =   "SkillPts"
            Height          =   195
            Left            =   255
            TabIndex        =   18
            Top             =   300
            Visible         =   0   'False
            Width           =   555
         End
         Begin VB.Label lblTurns 
            Caption         =   "Turns"
            Enabled         =   0   'False
            Height          =   195
            Left            =   1875
            TabIndex        =   4
            Top             =   300
            Width           =   825
         End
      End
   End
   Begin VB.Frame fraTrigger 
      BorderStyle     =   0  'None
      Height          =   2850
      Index           =   1
      Left            =   120
      TabIndex        =   31
      Top             =   375
      Width           =   5655
      Begin VB.Frame fraPut 
         Height          =   2115
         Left            =   60
         TabIndex        =   64
         Top             =   3360
         Width           =   5535
         Begin VB.TextBox txtIfText 
            Height          =   315
            Left            =   1200
            TabIndex        =   136
            Text            =   "Text1"
            Top             =   795
            Width           =   4215
         End
         Begin VB.ComboBox cmbEachList 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   2
            ItemData        =   "Am_EventPackage.frx":000C
            Left            =   120
            List            =   "Am_EventPackage.frx":000E
            Style           =   2  'Dropdown List
            TabIndex        =   127
            Top             =   1680
            Width           =   2115
         End
         Begin VB.ComboBox cmbEachList 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   1
            ItemData        =   "Am_EventPackage.frx":0010
            Left            =   2280
            List            =   "Am_EventPackage.frx":0012
            Style           =   2  'Dropdown List
            TabIndex        =   125
            Top             =   420
            Width           =   2115
         End
         Begin VB.CheckBox chkPut 
            Caption         =   "Return?"
            Height          =   405
            Left            =   4485
            TabIndex        =   123
            Top             =   375
            Width           =   945
         End
         Begin VB.ComboBox cmbVar 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   0
            Left            =   1890
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   71
            Top             =   420
            Width           =   2475
         End
         Begin VB.ComboBox cmbContext 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   0
            ItemData        =   "Am_EventPackage.frx":0014
            Left            =   120
            List            =   "Am_EventPackage.frx":0016
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   70
            Top             =   420
            Width           =   1695
         End
         Begin VB.ComboBox cmbVar 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   2
            Left            =   1860
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   66
            Top             =   1680
            Width           =   2475
         End
         Begin VB.ComboBox cmbContext 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   2
            Left            =   120
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   65
            Top             =   1680
            Width           =   1695
         End
         Begin VB.TextBox txtQuestName 
            Height          =   300
            Left            =   120
            ScrollBars      =   2  'Vertical
            TabIndex        =   129
            Text            =   "Text1"
            Top             =   420
            Width           =   5265
         End
         Begin VB.ComboBox cmbVar 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   1
            Left            =   2940
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   68
            Top             =   810
            Width           =   2475
         End
         Begin VB.ComboBox cmbContext 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   1
            Left            =   1200
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   67
            Top             =   810
            Width           =   1695
         End
         Begin VB.ComboBox cmbOp 
            Appearance      =   0  'Flat
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   69
            Top             =   810
            Width           =   1035
         End
         Begin VB.TextBox txtQuestDetails 
            Height          =   1215
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   128
            Text            =   "Am_EventPackage.frx":0018
            Top             =   780
            Width           =   5295
         End
         Begin VB.TextBox txtPut 
            Height          =   975
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   126
            Text            =   "Am_EventPackage.frx":001E
            Top             =   420
            Width           =   4215
         End
         Begin VB.ComboBox cmbEachList 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   0
            ItemData        =   "Am_EventPackage.frx":0024
            Left            =   120
            List            =   "Am_EventPackage.frx":0026
            Style           =   2  'Dropdown List
            TabIndex        =   124
            Top             =   420
            Width           =   2115
         End
         Begin VB.Label lblPut 
            Caption         =   "Put:"
            Height          =   195
            Left            =   120
            TabIndex        =   73
            Top             =   180
            Width           =   4215
         End
         Begin VB.Label lblPutInto 
            Caption         =   "Into:"
            Height          =   195
            Left            =   120
            TabIndex        =   72
            Top             =   1440
            Width           =   4155
         End
      End
      Begin VB.Frame fraPlayWAV 
         Height          =   2115
         Left            =   60
         TabIndex        =   32
         Top             =   3360
         Width           =   5535
         Begin VB.CommandButton btnPlayWAV 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Browse..."
            Height          =   315
            Left            =   3060
            TabIndex        =   36
            Top             =   405
            Width           =   1095
         End
         Begin VB.TextBox txtPlayWAV 
            Height          =   285
            Left            =   120
            TabIndex        =   35
            Top             =   420
            Width           =   2865
         End
         Begin VB.CommandButton btnPlayWAVTest 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Play"
            Height          =   315
            Left            =   4275
            TabIndex        =   34
            Top             =   405
            Width           =   1095
         End
         Begin VB.CheckBox chkPlayWAV 
            Caption         =   "With pause"
            Height          =   195
            Left            =   1860
            TabIndex        =   33
            Top             =   180
            Width           =   1155
         End
         Begin VB.Label lblPlayWAV 
            Caption         =   "Play WAV:"
            Height          =   195
            Left            =   120
            TabIndex        =   37
            Top             =   180
            Width           =   1635
         End
      End
      Begin VB.Frame fraMoveParty 
         Height          =   2115
         Left            =   60
         TabIndex        =   74
         Top             =   3360
         Width           =   5535
         Begin VB.ComboBox cmbMovePartyAreas 
            Appearance      =   0  'Flat
            Height          =   315
            Left            =   120
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   134
            Top             =   420
            Width           =   1695
         End
         Begin VB.TextBox txtMovePartyMapName 
            Height          =   315
            Left            =   1860
            TabIndex        =   132
            Text            =   "Text1"
            Top             =   420
            Visible         =   0   'False
            Width           =   2475
         End
         Begin VB.ComboBox cmbMovePartyMaps 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   117
            Top             =   420
            Width           =   4215
         End
         Begin VB.ComboBox cmbVar 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   4
            Left            =   1860
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   78
            Top             =   1620
            Width           =   2475
         End
         Begin VB.ComboBox cmbContext 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   4
            ItemData        =   "Am_EventPackage.frx":0028
            Left            =   120
            List            =   "Am_EventPackage.frx":002A
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   77
            Top             =   1620
            Width           =   1695
         End
         Begin VB.ComboBox cmbVar 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   3
            Left            =   1860
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   76
            Top             =   1020
            Width           =   2475
         End
         Begin VB.ComboBox cmbContext 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   3
            Left            =   120
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   75
            Top             =   1020
            Width           =   1695
         End
         Begin VB.Label lblMoveParty 
            Caption         =   "Move To Area:                Map Name:"
            Height          =   195
            Left            =   120
            TabIndex        =   133
            Top             =   180
            Width           =   4215
         End
         Begin VB.Label Label12 
            Caption         =   "To MapY:"
            Height          =   195
            Left            =   120
            TabIndex        =   80
            Top             =   1380
            Width           =   1095
         End
         Begin VB.Label Label13 
            Caption         =   "To MapX:"
            Height          =   195
            Left            =   120
            TabIndex        =   79
            Top             =   780
            Width           =   1095
         End
      End
      Begin VB.CommandButton btnDelete 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Cut"
         Height          =   315
         Left            =   4500
         TabIndex        =   44
         Top             =   780
         Width           =   1095
      End
      Begin VB.CommandButton btnInsert 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Insert"
         Height          =   315
         Left            =   4500
         TabIndex        =   43
         Top             =   360
         Width           =   1095
      End
      Begin VB.CommandButton btnEdit 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Details >>"
         Height          =   315
         Left            =   4500
         TabIndex        =   42
         Top             =   2400
         Width           =   1095
      End
      Begin VB.ListBox lstThings 
         Height          =   2205
         Left            =   60
         TabIndex        =   41
         Top             =   300
         Width           =   4335
      End
      Begin VB.ComboBox cmbStatement 
         Height          =   315
         Left            =   60
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   40
         Top             =   3045
         Width           =   2775
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Height          =   315
         Left            =   4500
         TabIndex        =   39
         Top             =   1380
         Width           =   1095
      End
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Height          =   315
         Left            =   4500
         TabIndex        =   38
         Top             =   1800
         Width           =   1095
      End
      Begin VB.Frame fraBuy 
         Height          =   2115
         Left            =   60
         TabIndex        =   111
         Top             =   3360
         Width           =   5535
         Begin VB.ComboBox cmbBuyStyle 
            Appearance      =   0  'Flat
            Height          =   315
            ItemData        =   "Am_EventPackage.frx":002C
            Left            =   120
            List            =   "Am_EventPackage.frx":002E
            Style           =   2  'Dropdown List
            TabIndex        =   114
            Top             =   420
            Width           =   1275
         End
         Begin VB.ComboBox cmbVar 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   6
            Left            =   3180
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   113
            Top             =   420
            Width           =   2235
         End
         Begin VB.ComboBox cmbContext 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   6
            ItemData        =   "Am_EventPackage.frx":0030
            Left            =   1440
            List            =   "Am_EventPackage.frx":0032
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   112
            Top             =   420
            Width           =   1695
         End
         Begin VB.Label lblHaggle 
            Caption         =   "DialogBuySell:"
            Height          =   195
            Left            =   120
            TabIndex        =   116
            Top             =   180
            Width           =   1260
         End
         Begin VB.Label Label38 
            Caption         =   "BuySell Rate as a Percent:"
            Height          =   195
            Left            =   1440
            TabIndex        =   115
            Top             =   180
            Width           =   2655
         End
      End
      Begin VB.Frame fraDialogDice 
         Height          =   2115
         Left            =   60
         TabIndex        =   91
         Top             =   3360
         Width           =   5535
         Begin VB.ComboBox cmbContext 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   5
            ItemData        =   "Am_EventPackage.frx":0034
            Left            =   1200
            List            =   "Am_EventPackage.frx":0036
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   99
            Top             =   1680
            Width           =   1695
         End
         Begin VB.ComboBox cmbVar 
            Appearance      =   0  'Flat
            Height          =   315
            Index           =   5
            Left            =   2940
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   98
            Top             =   1680
            Width           =   2475
         End
         Begin VB.ComboBox cmbDialogDice 
            Appearance      =   0  'Flat
            Height          =   315
            Left            =   3900
            Style           =   2  'Dropdown List
            TabIndex        =   96
            Top             =   1320
            Width           =   1515
         End
         Begin VB.TextBox txtDialogDiceCreature 
            Height          =   285
            Left            =   120
            TabIndex        =   93
            Text            =   "Text1"
            Top             =   1320
            Width           =   3675
         End
         Begin VB.TextBox txtDialogDiceSays 
            Height          =   615
            Left            =   120
            MultiLine       =   -1  'True
            TabIndex        =   92
            Text            =   "Am_EventPackage.frx":0038
            Top             =   420
            Width           =   5295
         End
         Begin VB.Label Label28 
            Caption         =   "Save Roll In:"
            Height          =   195
            Left            =   180
            TabIndex        =   100
            Top             =   1740
            Width           =   975
         End
         Begin VB.Label Label27 
            Caption         =   "Rolls:"
            Height          =   195
            Left            =   3900
            TabIndex        =   97
            Top             =   1080
            Width           =   1155
         End
         Begin VB.Label Label24 
            Caption         =   "Creature:"
            Height          =   195
            Left            =   120
            TabIndex        =   95
            Top             =   1080
            Width           =   1635
         End
         Begin VB.Label Label5 
            Caption         =   "DialogDice Says:"
            Height          =   195
            Left            =   120
            TabIndex        =   94
            Top             =   180
            Width           =   1410
         End
      End
      Begin VB.Frame fraCombatTarget 
         Height          =   2115
         Left            =   60
         TabIndex        =   120
         Top             =   3360
         Width           =   5535
         Begin VB.ComboBox cmbCombatTarget 
            Appearance      =   0  'Flat
            Height          =   315
            ItemData        =   "Am_EventPackage.frx":003E
            Left            =   120
            List            =   "Am_EventPackage.frx":0040
            Style           =   2  'Dropdown List
            TabIndex        =   121
            Top             =   420
            Width           =   1995
         End
         Begin VB.Label Label37 
            Caption         =   "CombatTarget:"
            Height          =   195
            Left            =   120
            TabIndex        =   122
            Top             =   180
            Width           =   1935
         End
      End
      Begin VB.Frame fraCutScene 
         Height          =   2115
         Left            =   60
         TabIndex        =   104
         Top             =   3360
         Width           =   5535
         Begin VB.TextBox txtCutScene 
            Height          =   1155
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   110
            Text            =   "Am_EventPackage.frx":0042
            Top             =   840
            Width           =   5295
         End
         Begin VB.ComboBox cmbCutScene 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   109
            Top             =   420
            Width           =   2235
         End
         Begin VB.TextBox txtCutScenePicture 
            Height          =   285
            Left            =   2400
            TabIndex        =   106
            Top             =   435
            Width           =   1845
         End
         Begin VB.CommandButton btnBrowseCutScene 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Browse..."
            Height          =   315
            Left            =   4320
            TabIndex        =   105
            Top             =   420
            Width           =   1095
         End
         Begin VB.Label Label36 
            Caption         =   "Picture:"
            Height          =   195
            Left            =   2400
            TabIndex        =   108
            Top             =   180
            Width           =   1635
         End
         Begin VB.Label Label18 
            Caption         =   "CutScene:"
            Height          =   195
            Left            =   120
            TabIndex        =   107
            Top             =   180
            Width           =   1635
         End
      End
      Begin VB.Frame fraDialogShow 
         Height          =   2115
         Left            =   60
         TabIndex        =   45
         Top             =   3360
         Width           =   5535
         Begin VB.ComboBox cmbDialogShow 
            Appearance      =   0  'Flat
            Height          =   315
            ItemData        =   "Am_EventPackage.frx":0048
            Left            =   3720
            List            =   "Am_EventPackage.frx":004A
            Style           =   2  'Dropdown List
            TabIndex        =   102
            Top             =   420
            Width           =   1695
         End
         Begin VB.TextBox txtCreatureSay 
            Height          =   1035
            Left            =   120
            MultiLine       =   -1  'True
            TabIndex        =   47
            Text            =   "Am_EventPackage.frx":004C
            Top             =   960
            Width           =   5295
         End
         Begin VB.TextBox txtCreatureName 
            Height          =   285
            Left            =   120
            TabIndex        =   46
            Text            =   "Text1"
            Top             =   420
            Width           =   3495
         End
         Begin VB.Label Label30 
            Caption         =   "Style:"
            Height          =   195
            Left            =   3720
            TabIndex        =   103
            Top             =   180
            Width           =   1155
         End
         Begin VB.Label Label6 
            Caption         =   "Says:"
            Height          =   195
            Left            =   120
            TabIndex        =   49
            Top             =   720
            Width           =   1155
         End
         Begin VB.Label lblDialogShow 
            Caption         =   "DialogShow Creature:"
            Height          =   195
            Left            =   120
            TabIndex        =   48
            Top             =   180
            Width           =   1635
         End
      End
      Begin VB.Frame fraRunes 
         Height          =   2115
         Left            =   60
         TabIndex        =   81
         Top             =   3360
         Width           =   5535
         Begin VB.CheckBox chkRunes 
            Caption         =   "Can Save Against?"
            Height          =   195
            Index           =   1
            Left            =   2880
            TabIndex        =   119
            Top             =   1500
            Width           =   1695
         End
         Begin VB.CheckBox chkRunes 
            Caption         =   "Can Fail?"
            Height          =   195
            Index           =   0
            Left            =   1260
            TabIndex        =   118
            Top             =   1500
            Width           =   1275
         End
         Begin VB.ComboBox cmbRune 
            Height          =   315
            Index           =   5
            Left            =   3720
            Style           =   2  'Dropdown List
            TabIndex        =   87
            Top             =   840
            Width           =   1695
         End
         Begin VB.ComboBox cmbRune 
            Height          =   315
            Index           =   4
            Left            =   1920
            Style           =   2  'Dropdown List
            TabIndex        =   86
            Top             =   840
            Width           =   1695
         End
         Begin VB.ComboBox cmbRune 
            Height          =   315
            Index           =   3
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   85
            Top             =   840
            Width           =   1695
         End
         Begin VB.ComboBox cmbRune 
            Height          =   315
            Index           =   2
            Left            =   3720
            Style           =   2  'Dropdown List
            TabIndex        =   84
            Top             =   420
            Width           =   1695
         End
         Begin VB.ComboBox cmbRune 
            Height          =   315
            Index           =   1
            Left            =   1920
            Style           =   2  'Dropdown List
            TabIndex        =   83
            Top             =   420
            Width           =   1695
         End
         Begin VB.ComboBox cmbRune 
            Height          =   315
            Index           =   0
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   82
            Top             =   420
            Width           =   1695
         End
         Begin VB.Label lblRunes 
            Caption         =   "Runes:"
            Height          =   195
            Left            =   120
            TabIndex        =   88
            Top             =   180
            Width           =   1275
         End
      End
      Begin VB.Frame fraPlaySFX 
         Height          =   2115
         Left            =   60
         TabIndex        =   50
         Top             =   3360
         Width           =   5535
         Begin VB.PictureBox picPlaySFXTest 
            AutoRedraw      =   -1  'True
            Height          =   555
            Left            =   120
            ScaleHeight     =   33
            ScaleMode       =   3  'Pixel
            ScaleWidth      =   345
            TabIndex        =   58
            Top             =   1440
            Width           =   5235
         End
         Begin VB.CommandButton btnPlaySFXTest 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Test"
            Height          =   315
            Left            =   4260
            TabIndex        =   57
            Top             =   420
            Width           =   1095
         End
         Begin VB.ComboBox cmbPlaySFXAnimate 
            Appearance      =   0  'Flat
            Height          =   315
            ItemData        =   "Am_EventPackage.frx":0052
            Left            =   1320
            List            =   "Am_EventPackage.frx":0054
            Style           =   2  'Dropdown List
            TabIndex        =   56
            Top             =   1020
            Width           =   1695
         End
         Begin VB.ComboBox cmbPlaySFXFrom 
            Appearance      =   0  'Flat
            Height          =   315
            ItemData        =   "Am_EventPackage.frx":0056
            Left            =   120
            List            =   "Am_EventPackage.frx":0058
            Style           =   2  'Dropdown List
            TabIndex        =   55
            Top             =   1020
            Width           =   1035
         End
         Begin VB.CommandButton btnPlaySFX 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Browse..."
            Height          =   315
            Left            =   3060
            TabIndex        =   54
            Top             =   420
            Width           =   1095
         End
         Begin VB.TextBox txtPlaySFX 
            Height          =   285
            Left            =   120
            TabIndex        =   53
            Top             =   435
            Width           =   2865
         End
         Begin VB.ComboBox cmbPlaySFXSpeed 
            Appearance      =   0  'Flat
            Height          =   315
            ItemData        =   "Am_EventPackage.frx":005A
            Left            =   3180
            List            =   "Am_EventPackage.frx":005C
            Style           =   2  'Dropdown List
            TabIndex        =   52
            Top             =   1020
            Width           =   1455
         End
         Begin VB.TextBox txtPlaySFXFrames 
            Height          =   285
            Left            =   4800
            MaxLength       =   3
            TabIndex        =   51
            Text            =   "256"
            Top             =   1020
            Width           =   375
         End
         Begin VB.Label Label9 
            Caption         =   "Animate As:"
            Height          =   195
            Left            =   1260
            TabIndex        =   63
            Top             =   780
            Width           =   1275
         End
         Begin VB.Label Label8 
            Caption         =   "From:"
            Height          =   195
            Left            =   120
            TabIndex        =   62
            Top             =   780
            Width           =   495
         End
         Begin VB.Label Label7 
            Caption         =   "PlaySFX:"
            Height          =   195
            Left            =   120
            TabIndex        =   61
            Top             =   180
            Width           =   2175
         End
         Begin VB.Label Label10 
            Caption         =   "Speed:"
            Height          =   195
            Left            =   3180
            TabIndex        =   60
            Top             =   780
            Width           =   1335
         End
         Begin VB.Label Label11 
            Caption         =   "Frames:"
            Height          =   195
            Left            =   4800
            TabIndex        =   59
            Top             =   780
            Width           =   555
         End
      End
      Begin VB.Label lblAttached 
         Caption         =   "Statements"
         Height          =   195
         Left            =   60
         TabIndex        =   90
         Top             =   60
         Width           =   4335
      End
      Begin VB.Label lblStatement 
         Caption         =   "Statement:"
         Height          =   195
         Left            =   75
         TabIndex        =   89
         Top             =   2820
         Width           =   795
      End
   End
   Begin VB.PictureBox picSFXMask 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      BackColor       =   &H0080C0FF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   795
      Left            =   5940
      ScaleHeight     =   53
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   85
      TabIndex        =   28
      Top             =   900
      Visible         =   0   'False
      Width           =   1275
   End
   Begin VB.PictureBox picSFXPic 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      BackColor       =   &H0080C0FF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   735
      Left            =   5940
      ScaleHeight     =   49
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   85
      TabIndex        =   27
      Top             =   60
      Visible         =   0   'False
      Width           =   1275
   End
   Begin MSComDlg.CommonDialog dlgFile 
      Left            =   5220
      Top             =   60
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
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
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2340
      TabIndex        =   0
      Top             =   3600
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabTrigger 
      Height          =   3375
      Left            =   60
      TabIndex        =   26
      Top             =   60
      Width           =   5775
      _ExtentX        =   10186
      _ExtentY        =   5953
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   5
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Object.Tag             =   "0"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Statements"
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Creatures"
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab4 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Items"
            Object.Tag             =   "3"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab5 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Triggers"
            Object.Tag             =   "4"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Cancel          =   -1  'True
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3540
      TabIndex        =   101
      Top             =   3600
      Width           =   1095
   End
End
Attribute VB_Name = "frmTriggerPropOld"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim TriggerX As Trigger
Dim StatementX As New Statement
Dim Dirty As Integer
Dim BaseHorz As Long
Dim BaseVert As Long
Const bdGeneral = 0
Const bdStatements = 1
Const bdCreatures = 2
Const bdItems = 3
Const bdTriggers = 4

Dim TrigName(255) As String
Dim VarContext(50) As String
Dim TotalContext As Integer
Dim VarOp(20) As String
Dim TotalOp As Integer
Dim VarVar(255) As String

Private Sub ResizeForm()
    If Me.WindowState <> 1 And tabTrigger.SelectedItem.Tag = bdStatements And btnEdit.Caption = "Details <<" Then
        fraTrigger(1).Height = Me.ScaleHeight - 65
        fraTrigger(1).Width = Me.ScaleWidth - 17
        tabTrigger.Height = Me.ScaleHeight - 39
        tabTrigger.Width = Me.ScaleWidth - 9
        lstThings.Height = Me.Height - 4545
        lstThings.Width = Me.Width - 1695
        btnInsert.Left = lstThings.Left + lstThings.Width + 105
        btnDelete.Left = lstThings.Left + lstThings.Width + 105
        btnCopy.Left = lstThings.Left + lstThings.Width + 105
        btnPaste.Left = lstThings.Left + lstThings.Width + 105
        btnInsert.Left = lstThings.Left + lstThings.Width + 105
        btnEdit.Left = lstThings.Left + lstThings.Width + 105
        lblStatement.Top = lstThings.Top + lstThings.Height + 105
        cmbStatement.Top = lblStatement.Top + lblStatement.Height + 45
        ' Move all Statement Frames
        fraBuy.Top = cmbStatement.Top + cmbStatement.Height
        fraCombatTarget.Top = cmbStatement.Top + cmbStatement.Height
        fraCutScene.Top = cmbStatement.Top + cmbStatement.Height
        fraDialogDice.Top = cmbStatement.Top + cmbStatement.Height
        fraDialogShow.Top = cmbStatement.Top + cmbStatement.Height
        fraMoveParty.Top = cmbStatement.Top + cmbStatement.Height
        fraPlaySFX.Top = cmbStatement.Top + cmbStatement.Height
        fraPlayWAV.Top = cmbStatement.Top + cmbStatement.Height
        fraPut.Top = cmbStatement.Top + cmbStatement.Height
        fraRunes.Top = cmbStatement.Top + cmbStatement.Height
        btnOk.Top = tabTrigger.Top + tabTrigger.Height + 7
        btnCancel.Top = tabTrigger.Top + tabTrigger.Height + 7
        btnApply.Top = tabTrigger.Top + tabTrigger.Height + 7
    ElseIf Me.WindowState = 0 Then
        Me.Height = 4445    ' Large Fonts = 4488
        Me.Width = 6030     ' Large Fonts = 5988
    End If
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTrigger.SelectedItem.Tag
            Case bdStatements
                TriggerStatementState = (btnEdit.Caption <> "Details <<")
                CollapseDetails TriggerStatementState
                Set StatementX = TriggerX.Statements.Item("S" & Format(lstThings.ItemData(lstThings.ListIndex)))
                ShowStatement
            Case bdTriggers
                frmMDI.EditProperties Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditProperties Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditProperties Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub CollapseDetails(Expand As Integer)
    ' Resize to show details
    Me.WindowState = 0
    If Expand = True And TriggerX.Statements.Count > 0 Then
        btnEdit.Caption = "Details <<"
        fraTrigger(1).Height = 371
        tabTrigger.Visible = False
        tabTrigger.Height = 397
        btnOk.Top = 408
        btnCancel.Top = 408
        btnApply.Top = 408
        ResizeForm
        tabTrigger.Visible = True
    Else
        btnEdit.Caption = "Details >>"
        fraTrigger(1).Width = 377: fraTrigger(1).Height = 189
        tabTrigger.Visible = False
        tabTrigger.Width = 385: tabTrigger.Height = 229
        lstThings.Width = 4335: lstThings.Height = 2400
        btnInsert.Left = lstThings.Left + lstThings.Width + 105
        btnDelete.Left = lstThings.Left + lstThings.Width + 105
        btnCopy.Left = lstThings.Left + lstThings.Width + 105
        btnPaste.Left = lstThings.Left + lstThings.Width + 105
        btnInsert.Left = lstThings.Left + lstThings.Width + 105
        btnEdit.Left = lstThings.Left + lstThings.Width + 105
        btnOk.Top = 240
        btnCancel.Top = 240
        btnApply.Top = 240
        Me.Height = 4445
        Me.Width = 6030
        tabTrigger.Visible = True
    End If
End Sub

Private Sub ChangeStatement()
    If StatementX.Statement <> cmbStatement.ItemData(cmbStatement.ListIndex) Then
        ' This wipes out the statement contents and makes it anew
        StatementX.Statement = cmbStatement.ItemData(cmbStatement.ListIndex)
        ShowStatement
    End If
End Sub

Private Sub CutThing()
    Dim c As Integer, j As Integer
    If lstThings.ListIndex > -1 Then
        Select Case tabTrigger.SelectedItem.Tag
            Case bdTriggers
                frmMDI.EditCut Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditCut Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCut Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
            Case bdStatements
                ' Used later to select next statement
                j = lstThings.ListIndex
                ' Delete the statement
                Set frmMDI.CopyBuffer = New Statement
                frmMDI.CopyBuffer.Copy TriggerX.Statements("S" & Format(lstThings.ItemData(lstThings.ListIndex)))
                frmMDI.BufferType = bdEditStatement
                TriggerX.Statements.Remove "S" & Format(lstThings.ItemData(lstThings.ListIndex))
                ' Delete the item from the displayed list
                lstThings.RemoveItem lstThings.ListIndex
                If lstThings.ListCount = 0 Then
                    btnDelete.Enabled = False
                    btnEdit.Caption = "Details >>"
                    btnEdit.Enabled = False
                    CollapseDetails False
                Else
                    If j = lstThings.ListCount Then
                        j = j - 1
                    End If
                    lstThings.ListIndex = j
                End If
         End Select
    End If
End Sub

Private Sub CopyThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabTrigger.SelectedItem.Tag
            Case bdStatements
                Set frmMDI.CopyBuffer = New Statement
                frmMDI.CopyBuffer.Copy TriggerX.Statements("S" & lstThings.ItemData(lstThings.ListIndex))
                frmMDI.BufferType = bdEditStatement
            Case bdTriggers
                frmMDI.EditCopy Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditCopy Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCopy Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
        End Select
    End If
End Sub

Private Sub PasteThing()
    Select Case tabTrigger.SelectedItem.Tag
        Case bdStatements
            If frmMDI.BufferType = bdEditStatement Then
                ' If no statements in the list yet, activate things
                If lstThings.ListCount = 0 Then
                    btnDelete.Enabled = True
                    btnEdit.Enabled = True
                    lstThings.AddItem "New Statement"
                    Set StatementX = TriggerX.AddStatement
                Else
                    lstThings.AddItem "New Statement", lstThings.ListIndex + 1
                    Set StatementX = TriggerX.AddStatement(lstThings.ItemData(lstThings.ListIndex))
                End If
                StatementX.Copy frmMDI.CopyBuffer
                ' Set up default Statement
                lstThings.ItemData(lstThings.NewIndex) = StatementX.Index
                ' Set list to highlight inserted statement
                lstThings.ListIndex = lstThings.NewIndex
                ShowStatement
            End If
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
End Sub

Private Sub InsertThing()
    Select Case tabTrigger.SelectedItem.Tag
        Case bdTriggers
            frmMDI.EditAdd Me.Tag, bdEditTrigger
        Case bdCreatures
            frmMDI.EditAdd Me.Tag, bdEditCreature
        Case bdItems
            frmMDI.EditAdd Me.Tag, bdEditItem
        Case bdStatements
            ' If no statements in the list yet, activate things
            If lstThings.ListCount = 0 Then
                btnDelete.Enabled = True
                btnEdit.Enabled = True
                lstThings.AddItem "New Statement"
                Set StatementX = TriggerX.AddStatement
            Else
                lstThings.AddItem "New Statement", lstThings.ListIndex + 1
                Set StatementX = TriggerX.AddStatement(lstThings.ItemData(lstThings.ListIndex))
            End If
            ' Set up default Statement
            lstThings.ItemData(lstThings.NewIndex) = StatementX.Index
            ' Set list to highlight inserted statement
            lstThings.ListIndex = lstThings.NewIndex
            ShowStatement
    End Select
End Sub

Public Sub ShowTrigger(InTree As TreeView, InTrig As Trigger, TrigType As Integer)
    Dim c As Integer
    On Error GoTo ErrorHandler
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
    ' Show correct info based on tab
    Select Case tabTrigger.SelectedItem.Tag
        Case bdGeneral
            fraTrigger(0).ZOrder 0
        Case bdStatements
            fraTrigger(1).ZOrder 0
    End Select
    SetDirty False
    Exit Sub
ErrorHandler:
    Select Case Err.Number
        Case Else
            MsgBox "ShowTrigger(): Error #" & Err.Number & ": " & Err.Description
    End Select
'    Resume Next
End Sub

Private Sub UpdateTrigger()
    Dim c As Integer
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
    If tabTrigger.SelectedItem.Tag = bdStatements Then
        ShowStatement
    End If
    ' Update ProjectList
    TreeViewX.Nodes(Me.Tag).Text = TriggerName(TriggerX.TriggerType) & " " & TriggerX.Name
    SetDirty False
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
End Sub

Private Sub ListStatements()
    Dim c As Integer
    lblAttached.Caption = "Statements"
    btnInsert.Caption = "Add"
    lstThings.Clear
    If TriggerX.Statements.Count > 0 Then
        For c = 1 To TriggerX.Statements.Count
            lstThings.AddItem ""
            lstThings.ItemData(lstThings.NewIndex) = TriggerX.Statements(c).Index
            lstThings.ListIndex = lstThings.NewIndex
            Set StatementX = TriggerX.Statements("S" & lstThings.ItemData(lstThings.ListIndex))
            ShowStatement
        Next c
        lstThings.ListIndex = 0
        Set StatementX = TriggerX.Statements("S" & lstThings.ItemData(0))
        ShowStatement
        btnDelete.Enabled = True
        btnEdit.Enabled = True
        CollapseDetails TriggerStatementState
    Else
        btnDelete.Enabled = False
        btnEdit.Enabled = False
    End If
End Sub

Public Sub ListTriggers()
    Dim c As Integer
    lblAttached.Caption = "Triggers Attached to Trigger"
    btnInsert.Caption = "New"
    lstThings.Clear
    For c = 1 To TriggerX.Triggers.Count
        lstThings.AddItem TriggerName(TriggerX.Triggers(c).TriggerType) & " " & TriggerX.Triggers(c).Name
        lstThings.ItemData(lstThings.NewIndex) = TriggerX.Triggers(c).Index
    Next c
    btnDelete.Enabled = True
    btnEdit.Enabled = True
    btnEdit.Caption = "Edit..."
End Sub

Public Sub ListCreatures()
    Dim c As Integer
    lblAttached.Caption = "Creatures Attached to Trigger"
    btnInsert.Caption = "New"
    lstThings.Clear
    For c = 1 To TriggerX.Creatures.Count
        lstThings.AddItem TriggerX.Creatures(c).Name
        lstThings.ItemData(lstThings.NewIndex) = TriggerX.Creatures(c).Index
    Next c
    btnDelete.Enabled = True
    btnEdit.Enabled = True
    btnEdit.Caption = "Edit..."
End Sub

Public Sub ListItems()
    Dim c As Integer
    lblAttached.Caption = "Items Attached to Trigger"
    btnInsert.Caption = "New"
    lstThings.Clear
    For c = 1 To TriggerX.Items.Count
        lstThings.AddItem TriggerX.Items(c).Name
        lstThings.ItemData(lstThings.NewIndex) = TriggerX.Items(c).Index
    Next c
    btnDelete.Enabled = True
    btnEdit.Enabled = True
    btnEdit.Caption = "Edit..."
End Sub

Private Sub InitGame()
    Const bdContextDice As Integer = 31
    Dim c As Integer, j As Integer, k As Integer
    Screen.MousePointer = 11
    BaseHorz = Me.ScaleWidth
    BaseVert = Me.ScaleHeight
    ' Load and Setup Statement names
'    SetUpStatementName cmbStatement
    ' Load and Setup Operators
    TotalOp = modDM.SetUpOp(VarOp)
    For c = 0 To TotalOp
        cmbOp.AddItem VarOp(c)
        cmbOp.ItemData(cmbOp.NewIndex) = c
    Next c
    ' Load and Setup Contexts
    For j = 0 To 6
        SetUpVarContext cmbContext(j)
    Next j
    ' Load and Setup PlaySFX
    cmbPlaySFXFrom.AddItem "Head"
    cmbPlaySFXFrom.AddItem "Center"
    cmbPlaySFXAnimate.AddItem "Fling"
    cmbPlaySFXAnimate.AddItem "Stream"
    cmbPlaySFXAnimate.AddItem "BurstHere"
    cmbPlaySFXAnimate.AddItem "BurstThere"
    cmbPlaySFXAnimate.AddItem "Down"
    cmbPlaySFXSpeed.AddItem "Fast"
    cmbPlaySFXSpeed.AddItem "Medium"
    cmbPlaySFXSpeed.AddItem "Slow"
    ' Load and Setup Runes
    For c = 0 To 5
        cmbRune(c).AddItem "<None>"
        cmbRune(c).AddItem "Blood"
        cmbRune(c).AddItem "Bile"
        cmbRune(c).AddItem "Oil"
        cmbRune(c).AddItem "Nectar"
        cmbRune(c).AddItem "Fire"
        cmbRune(c).AddItem "Earth"
        cmbRune(c).AddItem "Water"
        cmbRune(c).AddItem "Air"
        cmbRune(c).AddItem "Time"
        cmbRune(c).AddItem "Moons"
        cmbRune(c).AddItem "Suns"
        cmbRune(c).AddItem "Space"
        cmbRune(c).AddItem "Insect"
        cmbRune(c).AddItem "Man"
        cmbRune(c).AddItem "Fish"
        cmbRune(c).AddItem "Animal"
        cmbRune(c).AddItem "Twilight"
        cmbRune(c).AddItem "Abyss"
        cmbRune(c).AddItem "Dreams"
        cmbRune(c).AddItem "Eternium"
    Next c
    ' Setup DialogDice list
    For c = 0 To 24
        cmbDialogDice.AddItem Trim(Str$(c Mod 5 + 1)) & "d" & Trim$(Str$(Int((c Mod 25) / 5) * 2 + 4))
    Next c
    cmbDialogDice.AddItem "1d20"
    ' Setup DialogShow Styles
    cmbDialogShow.AddItem "Normal"
    cmbDialogShow.ItemData(cmbDialogShow.NewIndex) = 0
    cmbDialogShow.AddItem "Brief Box"
    cmbDialogShow.ItemData(cmbDialogShow.NewIndex) = 1
    cmbDialogShow.AddItem "Reply WithPick"
    cmbDialogShow.ItemData(cmbDialogShow.NewIndex) = 2
    cmbDialogShow.AddItem "Reply WithText"
    cmbDialogShow.ItemData(cmbDialogShow.NewIndex) = 3
    cmbDialogShow.AddItem "Brief TextLine"
    cmbDialogShow.ItemData(cmbDialogShow.NewIndex) = 5
    ' Setup CutScene Styles
    cmbCutScene.AddItem "Picture Left, Text Right"
    cmbCutScene.AddItem "Picture Right, Text Left"
    cmbCutScene.AddItem "Picture Top, Text Bottom"
    cmbCutScene.AddItem "Picture Bottom, Text Top"
    cmbCutScene.AddItem "Picture Center"
    cmbCutScene.AddItem "Text Center"
    ' Setup Buy/Sell Styles
    cmbBuyStyle.AddItem "Creature"
    cmbBuyStyle.AddItem "Encounter"
    cmbBuyStyle.AddItem "Trigger"
    ' Setup Lasting (One Time, Charges, Turns)
    cmbLasting.AddItem "One Time"
    cmbLasting.AddItem "Charges"
    cmbLasting.AddItem "Turns"
    cmbLasting.AddItem "Infinte"
    Screen.MousePointer = 0
End Sub

Private Sub ShowStatement()
    Dim c As Integer, Text As String
    Dim CreatureX As Creature, ItemX As Item, TriggerZ As Trigger, AreaX As Area, MapX As Map
    For c = 0 To cmbStatement.ListCount - 1
        If cmbStatement.ItemData(c) = StatementX.Statement Then
            cmbStatement.ListIndex = c
            Exit For
        End If
    Next c
    ' Hide all parts of the Statement
    cmbContext(0).Top = 420: cmbVar(0).Top = 420
    cmbContext(1).Top = 810: cmbContext(1).Left = 1200
    cmbVar(1).Top = 810: cmbVar(1).Left = 2940
    txtIfText.Visible = False
    cmbContext(0).Visible = False: cmbVar(0).Visible = False
    chkPut.Visible = False: cmbOp.Enabled = True
    cmbOp.Visible = False: cmbContext(1).Visible = False: cmbVar(1).Visible = False
    lblPutInto.Visible = False: cmbContext(2).Visible = False: cmbVar(2).Visible = False
    cmbEachList(0).Visible = False: cmbEachList(1).Visible = False: cmbEachList(2).Visible = False
    cmbEachList(0).Clear: cmbEachList(1).Clear: cmbEachList(2).Clear
    chkRunes(0).Visible = False: chkRunes(1).Visible = False
    txtPut.Top = 420: txtPut.Height = 975
    txtPut.Visible = False: txtQuestName.Visible = False: txtQuestDetails.Visible = False
    ' Show the Statement
    Select Case StatementX.Statement
        Case 0  ' Empty
            lblPut.Caption = ""
            Text = "<None>"
            fraPut.ZOrder 0
        Case 1  ' Label
            lblPut.Caption = "Label"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "Label " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraPut.ZOrder 0
        Case 2  ' If
            lblPut.Caption = "If"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbOp.Visible = True
            cmbOp.ListIndex = StatementX.B(2)
            cmbContext(1).Visible = True
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "If " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp.List(cmbOp.ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex) & " Then"
            fraPut.ZOrder 0
        Case 3  ' Else
            lblPut.Caption = ""
            Text = "Else"
            fraPut.ZOrder 0
        Case 4  ' ElseIf
            lblPut.Caption = "ElseIf"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbOp.Visible = True
            cmbOp.ListIndex = StatementX.B(2)
            cmbContext(1).Visible = True
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "ElseIf " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp.List(cmbOp.ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraPut.ZOrder 0
        Case 5  ' And
            lblPut.Caption = "And"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbOp.Visible = True
            cmbOp.ListIndex = StatementX.B(2)
            cmbContext(1).Visible = True
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "And " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp.List(cmbOp.ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraPut.ZOrder 0
        Case 6  ' Or
            lblPut.Caption = "Or"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbOp.Visible = True
            cmbOp.ListIndex = StatementX.B(2)
            cmbContext(1).Visible = True
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "Or " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp.List(cmbOp.ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraPut.ZOrder 0
        Case 7  ' EndIf
            lblPut.Caption = ""
            Text = "EndIf"
            fraPut.ZOrder 0
        Case 8  ' While
            lblPut.Caption = "While"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbOp.ListIndex = StatementX.B(2)
            cmbOp.Visible = True
            cmbContext(1).Visible = True
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "While " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp.List(cmbOp.ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraPut.ZOrder 0
        Case 9  ' ForEach
            lblPut.Caption = "ForEach"
            cmbEachList(0).AddItem "CreatureA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 0
            cmbEachList(0).AddItem "CreatureB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 1
            cmbEachList(0).AddItem "CreatureC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 2
            cmbEachList(0).AddItem "ItemA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 3
            cmbEachList(0).AddItem "ItemB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 4
            cmbEachList(0).AddItem "ItemC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 5
            cmbEachList(0).AddItem "TriggerA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 6
            cmbEachList(0).AddItem "TriggerB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 7
            cmbEachList(0).AddItem "TriggerC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 8
            cmbEachList(0).Visible = True
            cmbEachList(0).ListIndex = StatementX.B(0)
            cmbEachList(1).Visible = True
            cmbEachList(1).ListIndex = StatementX.B(1)
            Text = "ForEach " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " In " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex)
            fraPut.ZOrder 0
        Case 10 ' Next
            lblPut.Caption = ""
            Text = "Next"
            fraPut.ZOrder 0
        Case 11 ' Branch
            lblPut.Caption = "Branch"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "Branch " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraPut.ZOrder 0
        Case 12 ' Put
            lblPut.Caption = "Put"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbOp.Visible = True
            cmbOp.ListIndex = StatementX.B(2)
            cmbContext(1).Visible = True
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            lblPutInto.Visible = True
            lblPutInto.Caption = "Into:"
            cmbContext(2).Visible = True
            For c = 0 To cmbContext(2).ListCount - 1
                If cmbContext(2).ItemData(c) = StatementX.B(5) Then
                    cmbContext(2).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(2).Visible = True
            For c = 0 To cmbVar(2).ListCount - 1
                If cmbVar(2).ItemData(c) = StatementX.B(6) Then
                    cmbVar(2).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "Put " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp.List(cmbOp.ListIndex) & " " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex) & " Into " & _
                cmbContext(2).List(cmbContext(2).ListIndex) & "." & _
                cmbVar(2).List(cmbVar(2).ListIndex)
            fraPut.ZOrder 0
        Case 13 ' Set
            lblPut.Caption = "Set:                                          Equal To:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "CreatureNow"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 0
            cmbEachList(0).AddItem "CreatureA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 1
            cmbEachList(0).AddItem "CreatureB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 2
            cmbEachList(0).AddItem "CreatureC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 3
            cmbEachList(0).AddItem "CreatureTarget"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 4
            cmbEachList(0).AddItem "EncounterNow"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 5
            cmbEachList(0).AddItem "EncounterA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 6
            cmbEachList(0).AddItem "EncounterB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 7
            cmbEachList(0).AddItem "EncounterC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 8
            cmbEachList(0).AddItem "EncounterTarget"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 9
            cmbEachList(0).AddItem "ItemNow"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 10
            cmbEachList(0).AddItem "ItemA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 11
            cmbEachList(0).AddItem "ItemB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 12
            cmbEachList(0).AddItem "ItemC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 13
            cmbEachList(0).AddItem "ItemTarget"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 14
            cmbEachList(0).AddItem "TileNow"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 15
            cmbEachList(0).AddItem "TileA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 16
            cmbEachList(0).AddItem "TileB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 17
            cmbEachList(0).AddItem "TileC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 18
            cmbEachList(0).AddItem "TileTarget"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 19
            cmbEachList(0).AddItem "TriggerNow"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 20
            cmbEachList(0).AddItem "TriggerA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 21
            cmbEachList(0).AddItem "TriggerB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 22
            cmbEachList(0).AddItem "TriggerC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 23
            cmbEachList(0).AddItem "TriggerTarget"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 24
            cmbEachList(0).ListIndex = StatementX.B(0)
            cmbEachList(1).Visible = True
            cmbEachList(1).ListIndex = StatementX.B(1)
            Text = "Set " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " = " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex)
            fraPut.ZOrder 0
        Case 14 ' Select
            lblPut.Caption = "Select"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "Select " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraPut.ZOrder 0
        Case 15 ' Case
            lblPut.Caption = "Case:"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "Case " & cmbContext(0).List(cmbContext(0).ListIndex) & _
                "." & cmbVar(0).List(cmbVar(0).ListIndex)
            fraPut.ZOrder 0
        Case 16 ' EndSelect
            lblPut.Caption = ""
            Text = "EndSelect"
            fraPut.ZOrder 0
        Case 17 ' Exit
            lblPut.Caption = "Exit:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "Trigger"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 0
            cmbEachList(0).AddItem "Loop"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 1
            cmbEachList(0).AddItem "Abort"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 2
            cmbEachList(0).ListIndex = StatementX.B(0)
            Text = "Exit " & cmbEachList(0).List(cmbEachList(0).ListIndex)
            fraPut.ZOrder 0
        Case 18 ' CopyCreature
            lblPut.Caption = "CopyCreature:                          Into:"
            cmbEachList(0).Visible = True
            If TriggerX.Creatures.Count = 0 Then
                cmbEachList(0).AddItem "<None>"
                cmbEachList(0).ListIndex = 0
            Else
                For Each CreatureX In TriggerX.Creatures
                    cmbEachList(0).AddItem CreatureX.Name
                    cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = CreatureX.Index
                    If StatementX.B(0) = CreatureX.Index Then
                        cmbEachList(0).ListIndex = cmbEachList(0).NewIndex
                    End If
                Next CreatureX
                If cmbEachList(0).ListIndex < 0 Then
                    cmbEachList(0).ListIndex = 0
                End If
            End If
            cmbEachList(1).Visible = True
            cmbEachList(1).AddItem "EncounterNow"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 0
            cmbEachList(1).AddItem "EncounterA"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 1
            cmbEachList(1).AddItem "EncounterB"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 2
            cmbEachList(1).AddItem "EncounterC"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 3
            cmbEachList(1).AddItem "EncounterTarget"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 4
            cmbEachList(1).AddItem "Party"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 5
            cmbEachList(1).AddItem "TriggerNow"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 6
            cmbEachList(1).AddItem "TriggerA"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 7
            cmbEachList(1).AddItem "TriggerB"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 8
            cmbEachList(1).AddItem "TriggerC"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 9
            cmbEachList(1).AddItem "TriggerTarget"
            cmbEachList(1).ItemData(cmbEachList(1).NewIndex) = 10
            cmbEachList(1).ListIndex = StatementX.B(1)
            Text = "CopyCreature " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " Into " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex)
            fraPut.ZOrder 0
        Case 19 ' CopyItem
            lblPut.Caption = "CopyItem:                              Into:"
            cmbEachList(0).Visible = True
            If TriggerX.Items.Count = 0 Then
                cmbEachList(0).AddItem "<None>"
                cmbEachList(0).ListIndex = 0
            Else
                For Each ItemX In TriggerX.Items
                    cmbEachList(0).AddItem ItemX.Name
                    cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = ItemX.Index
                    If StatementX.B(0) = ItemX.Index Then
                        cmbEachList(0).ListIndex = cmbEachList(0).NewIndex
                    End If
                Next ItemX
                If cmbEachList(0).ListIndex < 0 Then
                    cmbEachList(0).ListIndex = 0
                End If
            End If
            cmbEachList(1).Visible = True
            cmbEachList(1).AddItem "CreatureNow"
            cmbEachList(1).AddItem "CreatureA"
            cmbEachList(1).AddItem "CreatureB"
            cmbEachList(1).AddItem "CreatureC"
            cmbEachList(1).AddItem "CreatureTarget"
            cmbEachList(1).AddItem "EncounterNow"
            cmbEachList(1).AddItem "EncounterA"
            cmbEachList(1).AddItem "EncounterB"
            cmbEachList(1).AddItem "EncounterC"
            cmbEachList(1).AddItem "EncounterTarget"
            cmbEachList(1).AddItem "ItemNow"
            cmbEachList(1).AddItem "ItemA"
            cmbEachList(1).AddItem "ItemB"
            cmbEachList(1).AddItem "ItemC"
            cmbEachList(1).AddItem "ItemTarget"
            cmbEachList(1).AddItem "TriggerNow"
            cmbEachList(1).AddItem "TriggerA"
            cmbEachList(1).AddItem "TriggerB"
            cmbEachList(1).AddItem "TriggerC"
            cmbEachList(1).AddItem "TriggerTarget"
            cmbEachList(1).ListIndex = StatementX.B(1)
            Text = "CopyItem " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " Into " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex)
            fraPut.ZOrder 0
        Case 20 ' CopyTrigger
            lblPut.Caption = "CopyTrigger:                           Into:"
            cmbEachList(0).Visible = True
            If TriggerX.Triggers.Count = 0 Then
                cmbEachList(0).AddItem "<None>"
                cmbEachList(0).ListIndex = 0
            Else
                For Each TriggerZ In TriggerX.Triggers
                    cmbEachList(0).AddItem TriggerZ.Name
                    cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = TriggerZ.Index
                    If StatementX.B(0) = TriggerZ.Index Then
                        cmbEachList(0).ListIndex = cmbEachList(0).NewIndex
                    End If
                Next TriggerZ
                If cmbEachList(0).ListIndex < 0 Then
                    cmbEachList(0).ListIndex = 0
                End If
            End If
            cmbEachList(1).Visible = True
            cmbEachList(1).AddItem "CreatureNow"
            cmbEachList(1).AddItem "CreatureA"
            cmbEachList(1).AddItem "CreatureB"
            cmbEachList(1).AddItem "CreatureC"
            cmbEachList(1).AddItem "CreatureTarget"
            cmbEachList(1).AddItem "EncounterNow"
            cmbEachList(1).AddItem "EncounterA"
            cmbEachList(1).AddItem "EncounterB"
            cmbEachList(1).AddItem "EncounterC"
            cmbEachList(1).AddItem "EncounterTarget"
            cmbEachList(1).AddItem "ItemNow"
            cmbEachList(1).AddItem "ItemA"
            cmbEachList(1).AddItem "ItemB"
            cmbEachList(1).AddItem "ItemC"
            cmbEachList(1).AddItem "ItemTarget"
            cmbEachList(1).AddItem "Party"
            cmbEachList(1).AddItem "TriggerNow"
            cmbEachList(1).AddItem "TriggerA"
            cmbEachList(1).AddItem "TriggerB"
            cmbEachList(1).AddItem "TriggerC"
            cmbEachList(1).AddItem "TriggerTarget"
            cmbEachList(1).ListIndex = StatementX.B(1)
            Text = "CopyTrigger " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " Into " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex)
            fraPut.ZOrder 0
        Case 21 ' CopyTile
            cmbMovePartyMaps.Visible = False
            cmbMovePartyAreas.Visible = True
            txtMovePartyMapName.Visible = True
            lblMoveParty.Caption = "To Paint Level:              Tile Name:"
            ' List Levels
            cmbMovePartyAreas.Clear
            cmbMovePartyAreas.AddItem "Bottom"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 0
            cmbMovePartyAreas.AddItem "Bottom (Flip)"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 1
            cmbMovePartyAreas.AddItem "Middle"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 2
            cmbMovePartyAreas.AddItem "Middle (Flip)"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 3
            cmbMovePartyAreas.AddItem "Top"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 4
            cmbMovePartyAreas.AddItem "Top (Flip)"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 5
            cmbMovePartyAreas.ListIndex = StatementX.B(2)
            ' Show Tile Name
            txtMovePartyMapName.Text = StatementX.Text
            ' List X,Y Coordinates on Map
            For c = 0 To cmbContext(3).ListCount - 1
                If cmbContext(3).ItemData(c) = StatementX.B(0) Then
                    cmbContext(3).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbVar(3).ListCount - 1
                If cmbVar(3).ItemData(c) = StatementX.B(1) Then
                    cmbVar(3).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbContext(4).ListCount - 1
                If cmbContext(4).ItemData(c) = StatementX.B(3) Then
                    cmbContext(4).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbVar(4).ListCount - 1
                If cmbVar(4).ItemData(c) = StatementX.B(4) Then
                    cmbVar(4).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "CopyTile Level=" & cmbMovePartyAreas.List(cmbMovePartyAreas.ListIndex) & _
                " Name=" & StatementX.Text & _
                " At X=" & cmbContext(3).List(cmbContext(3).ListIndex) & "." & _
                cmbVar(3).List(cmbVar(3).ListIndex) & _
                " Y=" & cmbContext(4).List(cmbContext(4).ListIndex) & "." & _
                cmbVar(4).List(cmbVar(4).ListIndex)
            fraMoveParty.ZOrder 0
        Case 22 ' CopyText
            lblPut.Caption = "CopyText:"
            cmbContext(0).Visible = True
            cmbContext(0).Top = 1680
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            cmbVar(0).Top = 1680
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            lblPutInto.Visible = True
            lblPutInto.Caption = "Into:"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            Text = "CopyText '" & txtPut.Text & "' Into " & _
                cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex)
            fraPut.ZOrder 0
        Case 23 ' Runes
            lblRunes.Caption = "Runes:"
            Text = "Runes "
            For c = 0 To 5
                cmbRune(c).ListIndex = StatementX.B(c)
                Text = Text & cmbRune(c).List(cmbRune(c).ListIndex) & " "
            Next c
            For c = 0 To 1
                chkRunes(c).Visible = True
                chkRunes(c).Value = Abs((StatementX.B(6) And (2 ^ c)) > 0)
            Next c
            fraRunes.ZOrder 0
        Case 24 ' AddFactoid
            lblPut.Caption = "AddFactoid:"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            Text = "AddFactoid '" & txtPut.Text & "'"
            fraPut.ZOrder 0
        Case 25 ' AddJournalEntry
            lblPut.Caption = "AddJournalEntry:"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            Text = "AddJournalEntry '" & txtPut.Text & "'"
            fraPut.ZOrder 0
        Case 26 ' Destroy
            lblPut.Caption = "Destroy:"
            cmbEachList(0).AddItem "CreatureA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 0
            cmbEachList(0).AddItem "CreatureB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 1
            cmbEachList(0).AddItem "CreatureC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 2
            cmbEachList(0).AddItem "ItemA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 3
            cmbEachList(0).AddItem "ItemB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 4
            cmbEachList(0).AddItem "ItemC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 5
            cmbEachList(0).AddItem "TriggerA"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 6
            cmbEachList(0).AddItem "TriggerB"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 7
            cmbEachList(0).AddItem "TriggerC"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 8
            cmbEachList(0).Visible = True
            For c = 0 To cmbEachList(0).ListCount - 1
                If cmbEachList(0).ItemData(c) = StatementX.B(0) Then
                    cmbEachList(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbEachList(1).Visible = True
            cmbEachList(1).ListIndex = StatementX.B(1)
            Text = "Destroy " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " In " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex)
            fraPut.ZOrder 0
        Case 27 ' CombatApplyDamage
            lblPut.Caption = "CombatApplyDamage: (Pick a Creature to damage)"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "CreatureNow"
            cmbEachList(0).AddItem "CreatureA"
            cmbEachList(0).AddItem "CreatureB"
            cmbEachList(0).AddItem "CreatureC"
            cmbEachList(0).AddItem "CreatureTarget"
            cmbEachList(0).ListIndex = StatementX.B(0)
            cmbContext(1).Visible = True
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "CombatApplyDamage " & cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex) & " To " & cmbEachList(0).List(cmbEachList(0).ListIndex)
            fraPut.ZOrder 0
        Case 28 ' CombatRollAttack
            lblPut.Caption = "CombatRollAttack: (Select Bonus and Damage Type)"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            lblPutInto.Caption = "Damage Type:"
            lblPutInto.Visible = True
            cmbEachList(2).Visible = True
            For c = 0 To 8
                cmbEachList(2).AddItem SetUpResistanceType(c)
            Next c
            cmbEachList(2).ListIndex = StatementX.B(5)
            Text = "CombatRollAttack Bonus=" & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex)
            fraPut.ZOrder 0
        Case 29 ' CombatRollDamage
            lblPut.Caption = "CombatRollDamage:"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            chkPut.Visible = True
            chkPut.Caption = "Check Armor?"
            chkPut.Value = StatementX.B(2)
            lblPutInto.Caption = "Damage Type:"
            lblPutInto.Visible = True
            cmbEachList(2).Visible = True
            For c = 0 To 8
                cmbEachList(2).AddItem SetUpResistanceType(c)
            Next c
            cmbEachList(2).ListIndex = StatementX.B(5)
            Text = "CombatRollDamage " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " Type=" & cmbEachList(2).List(cmbEachList(2).ListIndex)
            fraPut.ZOrder 0
        Case 30 ' DestroyFactoid
            lblPut.Caption = "DestroyFactoid:"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            Text = "DestroyFactoid '" & txtPut.Text & "'"
            fraPut.ZOrder 0
        Case 31 ' TargetCreature
            lblPut.Caption = "TargetCreature:                        Motive:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "CreatureA"
            cmbEachList(0).AddItem "CreatureB"
            cmbEachList(0).AddItem "CreatureC"
            cmbEachList(0).AddItem "CreatureTarget"
            cmbEachList(0).ListIndex = StatementX.B(0)
            cmbEachList(1).Visible = True
            cmbEachList(1).AddItem "Any"
            cmbEachList(1).AddItem "Party Only"
            cmbEachList(1).AddItem "Creatures Only"
            cmbEachList(1).ListIndex = StatementX.B(1)
            chkPut.Visible = True
            chkPut.Caption = "Target Dead?"
            chkPut.Value = StatementX.B(2)
            lblPutInto.Visible = True
            lblPutInto.Caption = "Within Range:"
            cmbContext(1).Visible = True
            cmbContext(1).Top = 1680
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            cmbVar(1).Top = 1680
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "TargetCreature " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex) & _
                " Within Range = " & cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraPut.ZOrder 0
        Case 32 ' TargetItem
            lblPut.Caption = "TargetItem:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "ItemA"
            cmbEachList(0).AddItem "ItemB"
            cmbEachList(0).AddItem "ItemC"
            cmbEachList(0).ListIndex = StatementX.B(0)
            Text = "TargetItem " & cmbEachList(0).List(cmbEachList(0).ListIndex)
            fraPut.ZOrder 0
        Case 33 ' PlayWAV
            lblPlayWAV.Caption = "PlaySound:"
            txtPlayWAV.Text = StatementX.Text
            chkPlayWAV.Value = StatementX.B(0)
            Text = "PlaySound " & txtPlayWAV.Text
            If chkPlayWAV.Value = 1 Then
                Text = Text & " With Pause"
            End If
            fraPlayWAV.ZOrder 0
        Case 34 ' PlayMusic
            lblPlayWAV.Caption = "PlayMusic:"
            txtPlayWAV.Text = StatementX.Text
            chkPlayWAV.Value = StatementX.B(0)
            Text = "PlayMusic " & txtPlayWAV.Text
            If chkPlayWAV.Value = 1 Then
                Text = Text & " With Pause"
            End If
            fraPlayWAV.ZOrder 0
        Case 35 ' MoveParty (Within Area ONLY)
            cmbMovePartyMaps.Visible = True
            cmbMovePartyAreas.Visible = False
            txtMovePartyMapName.Visible = False
            lblMoveParty.Caption = "Move To Map:"
            ' List Maps
            cmbMovePartyMaps.Clear
            For Each MapX In frmMDI.Area.Plot.Maps
                cmbMovePartyMaps.AddItem MapX.Name
                cmbMovePartyMaps.ItemData(cmbMovePartyMaps.NewIndex) = MapX.Index
                If StatementX.B(5) = MapX.Index Then
                    cmbMovePartyMaps.ListIndex = cmbMovePartyMaps.NewIndex
                End If
            Next MapX
            ' List X,Y Coordinates on Map
            For c = 0 To cmbContext(3).ListCount - 1
                If cmbContext(3).ItemData(c) = StatementX.B(0) Then
                    cmbContext(3).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbVar(3).ListCount - 1
                If cmbVar(3).ItemData(c) = StatementX.B(1) Then
                    cmbVar(3).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbContext(4).ListCount - 1
                If cmbContext(4).ItemData(c) = StatementX.B(3) Then
                    cmbContext(4).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbVar(4).ListCount - 1
                If cmbVar(4).ItemData(c) = StatementX.B(4) Then
                    cmbVar(4).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "MoveParty Map=" & cmbMovePartyMaps.List(cmbMovePartyMaps.ListIndex) & _
                " At X=" & cmbContext(3).List(cmbContext(3).ListIndex) & "." & _
                cmbVar(3).List(cmbVar(3).ListIndex) & _
                " Y=" & cmbContext(4).List(cmbContext(4).ListIndex) & "." & _
                cmbVar(4).List(cmbVar(4).ListIndex)
            fraMoveParty.ZOrder 0
        Case 36 ' DialogShow
            txtCreatureName.Text = BreakText(StatementX.Text, 1)
            txtCreatureSay.Text = BreakText(StatementX.Text, 2)
            For c = 0 To cmbDialogShow.ListCount - 1
                If cmbDialogShow.ItemData(c) = StatementX.B(0) Then
                    cmbDialogShow.ListIndex = c
                    Exit For
                End If
            Next c
            Text = "DialogShow " & txtCreatureName.Text & " Says [" & cmbDialogShow.List(cmbDialogShow.ListIndex) & "] " & txtCreatureSay.Text
            fraDialogShow.ZOrder 0
        Case 37 ' DialogReply
            lblPut.Caption = "DialogReply:"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            Text = "DialogReply " & StatementX.Text
            fraPut.ZOrder 0
        Case 38 ' DialogAccept
            lblPut.Caption = "DialogAccept:"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "DialogAccept Into " & _
                cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex)
            fraPut.ZOrder 0
        Case 39 ' DialogDice
            txtDialogDiceCreature.Text = BreakText(StatementX.Text, 1)
            txtDialogDiceSays.Text = BreakText(StatementX.Text, 2)
            cmbDialogDice.ListIndex = StatementX.B(2)
            cmbContext(5).Visible = True
            For c = 0 To cmbContext(5).ListCount - 1
                If cmbContext(5).ItemData(c) = StatementX.B(0) Then
                    cmbContext(5).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(5).Visible = True
            For c = 0 To cmbVar(5).ListCount - 1
                If cmbVar(5).ItemData(c) = StatementX.B(1) Then
                    cmbVar(5).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "DialogDice " & cmbDialogDice.List(cmbDialogDice.ListIndex) & " " & _
                txtDialogDiceCreature.Text & " Says " & txtDialogDiceSays.Text & " Into " & _
                cmbContext(5).List(cmbContext(5).ListIndex) & "." & _
                cmbVar(5).List(cmbVar(5).ListIndex)
            fraDialogDice.ZOrder 0
        Case 40 ' DialogHide
            lblPut.Caption = ""
            Text = "DialogHide"
            fraPut.ZOrder 0
        Case 41 ' CutScene
            cmbCutScene.ListIndex = StatementX.B(0)
            txtCutScene.Text = BreakText(StatementX.Text, 1)
            txtCutScenePicture.Text = BreakText(StatementX.Text, 2)
            Text = "CutScene " & cmbCutScene.List(cmbCutScene.ListIndex)
            If StatementX.B(0) <> 5 Then
                Text = Text & " Picture = " & txtCutScenePicture.Text
            Else
                Text = Text & " '" & txtCutScene.Text & "'"
            End If
            fraCutScene.ZOrder 0
        Case 42 ' SorceryQueRunes
            lblRunes.Caption = "SorceryQueRunes:"
            Text = "SorceryQueRunes "
            chkRunes(0).Caption = "Check Only?"
            chkRunes(0).Visible = True
            chkRunes(0).Value = StatementX.B(6)
            If StatementX.B(6) > 0 Then
                Text = Text & "CheckOnly "
            End If
            For c = 0 To 5
                cmbRune(c).ListIndex = StatementX.B(c)
                Text = Text & cmbRune(c).List(cmbRune(c).ListIndex) & " "
            Next c
            fraRunes.ZOrder 0
        Case 43 ' CombatMove
            lblPut.Caption = "CombatMove:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "Toward"
            cmbEachList(0).AddItem "AwayFrom"
            cmbEachList(0).ListIndex = StatementX.B(0)
            cmbEachList(1).Visible = True
            cmbEachList(1).AddItem "Closest"
            cmbEachList(1).AddItem "Farthest"
            cmbEachList(1).AddItem "Strongest"
            cmbEachList(1).AddItem "Weakest"
            cmbEachList(1).AddItem "Random"
            cmbEachList(1).AddItem "CreatureTarget"
            cmbEachList(1).ListIndex = StatementX.B(1)
            Text = "CombatMove " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex)
            fraPut.ZOrder 0
        Case 44 ' CombatAttack
            lblPut.Caption = "CombatAttack:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "Claw/Bite"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 0
            cmbEachList(0).AddItem "Bite"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 1
            cmbEachList(0).AddItem "AttackWith"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 10
            cmbEachList(0).AddItem "Say"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 11
            cmbEachList(0).AddItem "Weapon"
            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 12
            For c = 0 To cmbEachList(0).ListCount - 1
                If cmbEachList(0).ItemData(c) = StatementX.B(0) Then
                    cmbEachList(0).ListIndex = c
                    Exit For
                End If
            Next c
            txtPut.Visible = True
            txtPut.Top = 840: txtPut.Height = 555
            txtPut.Text = StatementX.Text
            lblPutInto.Visible = True
            lblPutInto.Caption = "Does Damage:"
            cmbContext(1).Visible = True
            cmbContext(1).Top = 1680: cmbContext(1).Left = 120
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            cmbVar(1).Top = 1680: cmbVar(1).Left = 1860
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "CombatAttack " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " With " & _
                txtPut.Text & " = " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraPut.ZOrder 0
        Case 45 ' CombatTarget
            lblPut.Caption = "CombatTarget:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "Closest"
            cmbEachList(0).AddItem "Farthest"
            cmbEachList(0).AddItem "Strongest"
            cmbEachList(0).AddItem "Weakest"
            cmbEachList(0).AddItem "Random"
            cmbEachList(0).ListIndex = StatementX.B(0)
            Text = "CombatTarget " & cmbEachList(0).List(cmbEachList(0).ListIndex)
            fraPut.ZOrder 0
        Case 46 ' CombatSFX
            txtPlaySFX.Text = StatementX.Text
            cmbPlaySFXFrom.ListIndex = StatementX.B(0)
            cmbPlaySFXAnimate.ListIndex = StatementX.B(1)
            cmbPlaySFXSpeed.ListIndex = StatementX.B(2)
            txtPlaySFXFrames.Text = Format(StatementX.B(3), "##0")
            Text = "PlaySFX " & txtPlaySFX.Text & " " & _
                cmbPlaySFXFrom.List(cmbPlaySFXFrom.ListIndex) & " " & _
                cmbPlaySFXAnimate.List(cmbPlaySFXAnimate.ListIndex) & " " & _
                cmbPlaySFXSpeed.List(cmbPlaySFXSpeed.ListIndex)
            fraPlaySFX.ZOrder 0
        Case 47 ' Sorcery
            lblPut.Caption = "Sorcery FizzleRate:"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                 If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                     cmbContext(0).ListIndex = c
                     Exit For
                 End If
             Next c
             cmbVar(0).Visible = True
             For c = 0 To cmbVar(0).ListCount - 1
                 If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                     cmbVar(0).ListIndex = c
                     Exit For
                 End If
             Next c
             cmbOp.Visible = False
             cmbContext(1).Visible = False
             cmbVar(1).Visible = False
             Text = "Sorcery FizzleRate = " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                 cmbVar(0).List(cmbVar(0).ListIndex)
             fraPut.ZOrder 0
        Case 48 ' DialogBuySell
            cmbBuyStyle.ListIndex = StatementX.B(2)
            cmbContext(6).Visible = True
            For c = 0 To cmbContext(6).ListCount - 1
                If cmbContext(6).ItemData(c) = StatementX.B(0) Then
                    cmbContext(6).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(6).Visible = True
            For c = 0 To cmbVar(6).ListCount - 1
                If cmbVar(6).ItemData(c) = StatementX.B(1) Then
                    cmbVar(6).ListIndex = c
                    Exit For
                End If
            Next
            Text = "DialogBuySell From " & cmbBuyStyle.List(cmbBuyStyle.ListIndex) & " AtRate " & _
                cmbContext(6).List(cmbContext(6).ListIndex) & "." & _
                cmbVar(6).List(cmbVar(6).ListIndex)
            fraBuy.ZOrder 0
        Case 49 ' Not Used
            ' Not Used
        Case 50 ' ExecTrigger
            lblPut.Caption = "ExecTrigger:"
            cmbEachList(0).Visible = True
            If TriggerX.Triggers.Count = 0 Then
                cmbEachList(0).AddItem "<None>"
                cmbEachList(0).ListIndex = 0
            Else
                For c = 1 To TriggerX.Triggers.Count
                    cmbEachList(0).AddItem TriggerX.Triggers(c).Name
                    If c = StatementX.B(0) Then
                        cmbEachList(0).ListIndex = c - 1
                    End If
                Next c
                If cmbEachList(0).ListIndex < 0 Then
                    cmbEachList(0).ListIndex = 0
                End If
            End If
            Text = "ExecTrigger " & cmbEachList(0).List(cmbEachList(0).ListIndex)
            fraPut.ZOrder 0
        Case 51 ' DialogAcceptText
            lblPut.Caption = "DialogAcceptText and Save Into:"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next
            Text = "DialogAcceptText Into " & _
                cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex)
            fraPut.ZOrder 0
        Case 52 ' CombatStart
            lblPut.Caption = ""
            Text = "CombatStart"
            fraPut.ZOrder 0
        Case 53 ' Let
            lblPut.Caption = "Let"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbOp.Visible = True
            cmbOp.Enabled = False
            cmbOp.ListIndex = 0
            cmbContext(1).Visible = True
            For c = 0 To cmbContext(1).ListCount - 1
                If cmbContext(1).ItemData(c) = StatementX.B(3) Then
                    cmbContext(1).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(1).Visible = True
            For c = 0 To cmbVar(1).ListCount - 1
                If cmbVar(1).ItemData(c) = StatementX.B(4) Then
                    cmbVar(1).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "Let " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " = " & _
                cmbContext(1).List(cmbContext(1).ListIndex) & "." & _
                cmbVar(1).List(cmbVar(1).ListIndex)
            fraPut.ZOrder 0
        Case 54 ' TriggerComment
            lblPut.Caption = "TriggerComment:"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            Text = "' " & StatementX.Text
            fraPut.ZOrder 0
        Case 55 ' RandomizeEncounter
            lblPut.Caption = "RandomizeEncounter: (Enter Encounter Name)"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            Text = "RandomizeEncounter " & StatementX.Text
            fraPut.ZOrder 0
        Case 56 ' RandomizeTheme
            lblPut.Caption = "RandomizeTheme: (Enter Theme Name)"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            Text = "RandomizeTheme " & StatementX.Text
            fraPut.ZOrder 0
        Case 57 ' AwardExperience
            lblPut.Caption = "AwardExperience (Award to the Party or a specific Creature):"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "Party"
            cmbEachList(0).AddItem "CreatureNow"
            cmbEachList(0).AddItem "CreatureA"
            cmbEachList(0).AddItem "CreatureB"
            cmbEachList(0).AddItem "CreatureC"
            cmbEachList(0).AddItem "CreatureTarget"
            cmbEachList(0).ListIndex = StatementX.B(0)
            lblPutInto.Visible = True
            lblPutInto.Caption = "Experience Points to Award:"
            cmbContext(2).Visible = True
            For c = 0 To cmbContext(2).ListCount - 1
                If cmbContext(2).ItemData(c) = StatementX.B(5) Then
                    cmbContext(2).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(2).Visible = True
            For c = 0 To cmbVar(2).ListCount - 1
                If cmbVar(2).ItemData(c) = StatementX.B(6) Then
                    cmbVar(2).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "AwardExperience " & cmbContext(2).List(cmbContext(2).ListIndex) & "." & _
                cmbVar(2).List(cmbVar(2).ListIndex) & " To " & cmbEachList(0).List(cmbEachList(0).ListIndex)
            fraPut.ZOrder 0
        Case 58 ' MoveItem
            lblPut.Caption = "MoveItem:                                From:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "ItemNow"
            cmbEachList(0).AddItem "ItemA"
            cmbEachList(0).AddItem "ItemB"
            cmbEachList(0).AddItem "ItemC"
            cmbEachList(0).AddItem "ItemTarget"
            cmbEachList(0).ListIndex = StatementX.B(0)
            cmbEachList(1).Visible = True
            cmbEachList(1).AddItem "CreatureNow"
            cmbEachList(1).AddItem "CreatureA"
            cmbEachList(1).AddItem "CreatureB"
            cmbEachList(1).AddItem "CreatureC"
            cmbEachList(1).AddItem "CreatureTarget"
            cmbEachList(1).AddItem "EncounterNow"
            cmbEachList(1).AddItem "EncounterA"
            cmbEachList(1).AddItem "EncounterB"
            cmbEachList(1).AddItem "EncounterC"
            cmbEachList(1).AddItem "EncounterTarget"
            cmbEachList(1).AddItem "ItemNow"
            cmbEachList(1).AddItem "ItemA"
            cmbEachList(1).AddItem "ItemB"
            cmbEachList(1).AddItem "ItemC"
            cmbEachList(1).AddItem "ItemTarget"
            cmbEachList(1).AddItem "TriggerNow"
            cmbEachList(1).AddItem "TriggerA"
            cmbEachList(1).AddItem "TriggerB"
            cmbEachList(1).AddItem "TriggerC"
            cmbEachList(1).AddItem "TriggerTarget"
            cmbEachList(1).ListIndex = StatementX.B(1)
            chkPut.Visible = True
            chkPut.Caption = "Copy Only?"
            chkPut.Value = StatementX.B(2)
            lblPutInto.Caption = "To:"
            lblPutInto.Visible = True
            cmbEachList(2).Visible = True
            cmbEachList(2).AddItem "CreatureNow"
            cmbEachList(2).AddItem "CreatureA"
            cmbEachList(2).AddItem "CreatureB"
            cmbEachList(2).AddItem "CreatureC"
            cmbEachList(2).AddItem "CreatureTarget"
            cmbEachList(2).AddItem "EncounterNow"
            cmbEachList(2).AddItem "EncounterA"
            cmbEachList(2).AddItem "EncounterB"
            cmbEachList(2).AddItem "EncounterC"
            cmbEachList(2).AddItem "EncounterTarget"
            cmbEachList(2).AddItem "ItemNow"
            cmbEachList(2).AddItem "ItemA"
            cmbEachList(2).AddItem "ItemB"
            cmbEachList(2).AddItem "ItemC"
            cmbEachList(2).AddItem "ItemTarget"
            cmbEachList(2).AddItem "TriggerNow"
            cmbEachList(2).AddItem "TriggerA"
            cmbEachList(2).AddItem "TriggerB"
            cmbEachList(2).AddItem "TriggerC"
            cmbEachList(2).AddItem "TriggerTarget"
            cmbEachList(2).ListIndex = StatementX.B(3)
            Text = "MoveItem " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " From " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex) & " To " & cmbEachList(2).List(cmbEachList(2).ListIndex)
            fraPut.ZOrder 0
        Case 59 ' AddQuest
            lblPut.Caption = "AddQuest:"
            txtQuestName.Visible = True
            txtQuestName.Text = BreakText(StatementX.Text, 1)
            txtQuestDetails.Visible = True
            txtQuestDetails.Text = BreakText(StatementX.Text, 2)
            Text = "AddQuest '" & txtQuestName.Text & "'"
            fraPut.ZOrder 0
        Case 60 ' RemoveQuest
            lblPut.Caption = "RemoveQuest:"
            txtQuestName.Visible = True
            txtQuestName.Text = BreakText(StatementX.Text, 1)
            Text = "RemoveQuest '" & txtQuestName.Text & "'"
            fraPut.ZOrder 0
        Case 61 ' AnnotateMap
        Case 62 ' CombatAttackWithWeapon
            lblPut.Caption = ""
            Text = "CombatAttackWithWeapon"
            fraPut.ZOrder 0
        Case 63 ' CombatAttackWithSpecial
            lblPut.Caption = "CombatAttackWithSpecial (Type in Text of Attack)"
            txtPut.Visible = True
            txtPut.Text = StatementX.Text
            lblPutInto.Visible = True
            lblPutInto.Caption = "Damage (Choose Dice to roll Damage)"
            cmbContext(2).Visible = True
            For c = 0 To cmbContext(2).ListCount - 1
                If cmbContext(2).ItemData(c) = StatementX.B(5) Then
                    cmbContext(2).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(2).Visible = True
            For c = 0 To cmbVar(2).ListCount - 1
                If cmbVar(2).ItemData(c) = StatementX.B(6) Then
                    cmbVar(2).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "CombatAttackSpecial '" & txtPut.Text & "' Damage=" & cmbContext(2).List(cmbContext(2).ListIndex) & "." & _
                cmbVar(2).List(cmbVar(2).ListIndex)
            fraPut.ZOrder 0
        Case 64 ' MovePartyMapName
            cmbMovePartyMaps.Visible = False
            cmbMovePartyAreas.Visible = True
            txtMovePartyMapName.Visible = True
            lblMoveParty.Caption = "Move To Area:                Map Name:"
            ' List Areas
            cmbMovePartyAreas.Clear
            For Each AreaX In frmMDI.Tome.Areas
                cmbMovePartyAreas.AddItem AreaX.Name
                cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = AreaX.Index
                If StatementX.B(2) = AreaX.Index Then
                    cmbMovePartyAreas.ListIndex = cmbMovePartyAreas.NewIndex
                End If
            Next AreaX
            ' Show Map Name
            txtMovePartyMapName.Text = StatementX.Text
            ' List X,Y Coordinates on Map
            For c = 0 To cmbContext(3).ListCount - 1
                If cmbContext(3).ItemData(c) = StatementX.B(0) Then
                    cmbContext(3).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbVar(3).ListCount - 1
                If cmbVar(3).ItemData(c) = StatementX.B(1) Then
                    cmbVar(3).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbContext(4).ListCount - 1
                If cmbContext(4).ItemData(c) = StatementX.B(3) Then
                    cmbContext(4).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbVar(4).ListCount - 1
                If cmbVar(4).ItemData(c) = StatementX.B(4) Then
                    cmbVar(4).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "MovePartyMapName Area=" & cmbMovePartyAreas.List(cmbMovePartyAreas.ListIndex) & _
                " Map=" & StatementX.Text & _
                " At X=" & cmbContext(3).List(cmbContext(3).ListIndex) & "." & _
                cmbVar(3).List(cmbVar(3).ListIndex) & _
                " Y=" & cmbContext(4).List(cmbContext(4).ListIndex) & "." & _
                cmbVar(4).List(cmbVar(4).ListIndex)
            fraMoveParty.ZOrder 0
        Case 65 ' MoveCreature
            lblPut.Caption = "MoveCreature:                         From:"
            cmbEachList(0).Visible = True
            cmbEachList(0).AddItem "CreatureNow"
            cmbEachList(0).AddItem "CreatureA"
            cmbEachList(0).AddItem "CreatureB"
            cmbEachList(0).AddItem "CreatureC"
            cmbEachList(0).AddItem "CreatureTarget"
            cmbEachList(0).ListIndex = StatementX.B(0)
            cmbEachList(1).Visible = True
            cmbEachList(1).AddItem "CreatureNow"
            cmbEachList(1).AddItem "CreatureA"
            cmbEachList(1).AddItem "CreatureB"
            cmbEachList(1).AddItem "CreatureC"
            cmbEachList(1).AddItem "CreatureTarget"
            cmbEachList(1).AddItem "EncounterNow"
            cmbEachList(1).AddItem "EncounterA"
            cmbEachList(1).AddItem "EncounterB"
            cmbEachList(1).AddItem "EncounterC"
            cmbEachList(1).AddItem "EncounterTarget"
            cmbEachList(1).AddItem "ItemNow"
            cmbEachList(1).AddItem "ItemA"
            cmbEachList(1).AddItem "ItemB"
            cmbEachList(1).AddItem "ItemC"
            cmbEachList(1).AddItem "ItemTarget"
            cmbEachList(1).AddItem "TriggerNow"
            cmbEachList(1).AddItem "TriggerA"
            cmbEachList(1).AddItem "TriggerB"
            cmbEachList(1).AddItem "TriggerC"
            cmbEachList(1).AddItem "TriggerTarget"
            cmbEachList(1).AddItem "Party"
            cmbEachList(1).ListIndex = StatementX.B(1)
            chkPut.Visible = True
            chkPut.Caption = "Copy Only?"
            chkPut.Value = StatementX.B(2)
            lblPutInto.Caption = "To:"
            lblPutInto.Visible = True
            cmbEachList(2).Visible = True
            cmbEachList(2).AddItem "CreatureNow"
            cmbEachList(2).AddItem "CreatureA"
            cmbEachList(2).AddItem "CreatureB"
            cmbEachList(2).AddItem "CreatureC"
            cmbEachList(2).AddItem "CreatureTarget"
            cmbEachList(2).AddItem "EncounterNow"
            cmbEachList(2).AddItem "EncounterA"
            cmbEachList(2).AddItem "EncounterB"
            cmbEachList(2).AddItem "EncounterC"
            cmbEachList(2).AddItem "EncounterTarget"
            cmbEachList(2).AddItem "ItemNow"
            cmbEachList(2).AddItem "ItemA"
            cmbEachList(2).AddItem "ItemB"
            cmbEachList(2).AddItem "ItemC"
            cmbEachList(2).AddItem "ItemTarget"
            cmbEachList(2).AddItem "TriggerNow"
            cmbEachList(2).AddItem "TriggerA"
            cmbEachList(2).AddItem "TriggerB"
            cmbEachList(2).AddItem "TriggerC"
            cmbEachList(2).AddItem "TriggerTarget"
            cmbEachList(2).AddItem "Party"
            cmbEachList(2).ListIndex = StatementX.B(3)
            Text = "MoveCreature " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " From " & _
                cmbEachList(1).List(cmbEachList(1).ListIndex) & " To " & cmbEachList(2).List(cmbEachList(2).ListIndex)
            fraPut.ZOrder 0
        Case 66 ' IfText
            lblPut.Caption = "IfText"
            cmbContext(0).Visible = True
            For c = 0 To cmbContext(0).ListCount - 1
                If cmbContext(0).ItemData(c) = StatementX.B(0) Then
                    cmbContext(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbVar(0).Visible = True
            For c = 0 To cmbVar(0).ListCount - 1
                If cmbVar(0).ItemData(c) = StatementX.B(1) Then
                    cmbVar(0).ListIndex = c
                    Exit For
                End If
            Next c
            cmbOp.Visible = True
            cmbOp.ListIndex = StatementX.B(2)
            txtIfText.Text = StatementX.Text
            txtIfText.Visible = True
            Text = "IfText " & cmbContext(0).List(cmbContext(0).ListIndex) & "." & _
                cmbVar(0).List(cmbVar(0).ListIndex) & " " & _
                cmbOp.List(cmbOp.ListIndex) & " '" & _
                StatementX.Text & "' Then"
            fraPut.ZOrder 0
        Case 67 ' TargetEncounter
            lblPut.Caption = "TargetEncounter:"
            txtQuestName.Visible = True
            txtQuestName.Text = StatementX.Text
            Text = "TargetEncounter '" & txtQuestName.Text & "'"
            fraPut.ZOrder 0
        Case 68 ' TargetTile
            cmbMovePartyMaps.Visible = False
            cmbMovePartyAreas.Visible = True
            lblMoveParty.Caption = "At Paint Level:"
            ' List Levels
            cmbMovePartyAreas.Clear
            cmbMovePartyAreas.AddItem "Bottom"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 0
            cmbMovePartyAreas.AddItem "Middle"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 1
            cmbMovePartyAreas.AddItem "Top"
            cmbMovePartyAreas.ItemData(cmbMovePartyAreas.NewIndex) = 2
            cmbMovePartyAreas.ListIndex = StatementX.B(2)
            ' List X,Y Coordinates on Map
            For c = 0 To cmbContext(3).ListCount - 1
                If cmbContext(3).ItemData(c) = StatementX.B(0) Then
                    cmbContext(3).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbVar(3).ListCount - 1
                If cmbVar(3).ItemData(c) = StatementX.B(1) Then
                    cmbVar(3).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbContext(4).ListCount - 1
                If cmbContext(4).ItemData(c) = StatementX.B(3) Then
                    cmbContext(4).ListIndex = c
                    Exit For
                End If
            Next c
            For c = 0 To cmbVar(4).ListCount - 1
                If cmbVar(4).ItemData(c) = StatementX.B(4) Then
                    cmbVar(4).ListIndex = c
                    Exit For
                End If
            Next c
            Text = "TargetTile Level=" & cmbMovePartyAreas.List(cmbMovePartyAreas.ListIndex) & _
                " At X=" & cmbContext(3).List(cmbContext(3).ListIndex) & "." & _
                cmbVar(3).List(cmbVar(3).ListIndex) & _
                " Y=" & cmbContext(4).List(cmbContext(4).ListIndex) & "." & _
                cmbVar(4).List(cmbVar(4).ListIndex)
            fraMoveParty.ZOrder 0
        Case 69 ' PlayVideo
            lblPlayWAV.Caption = "PlayVideo:"
            txtPlayWAV.Text = StatementX.Text
            chkPlayWAV.Value = StatementX.B(0)
            Text = "PlayVideo " & txtPlayWAV.Text
            If chkPlayWAV.Value = 1 Then
                Text = Text & " With Pause"
            End If
            fraPlayWAV.ZOrder 0
'        Case 70 ' Find
'            lblPut.Caption = "Find"
'            cmbEachList(0).AddItem "CreatureA"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 0
'            cmbEachList(0).AddItem "CreatureB"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 1
'            cmbEachList(0).AddItem "CreatureC"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 2
'            cmbEachList(0).AddItem "ItemA"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 3
'            cmbEachList(0).AddItem "ItemB"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 4
'            cmbEachList(0).AddItem "ItemC"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 5
'            cmbEachList(0).AddItem "TriggerA"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 6
'            cmbEachList(0).AddItem "TriggerB"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 7
'            cmbEachList(0).AddItem "TriggerC"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 8
'            cmbEachList(0).Visible = True
'            cmbEachList(0).ListIndex = StatementX.B(0)
'            cmbEachList(1).Visible = True
'            cmbEachList(1).ListIndex = StatementX.B(1)
'            txtIfText.Text = StatementX.Text
'            txtIfText.Visible = True
'            Text = "Find " & cmbEachList(0).List(cmbEachList(0).ListIndex) & " In " & _
'                cmbEachList(1).List(cmbEachList(1).ListIndex) & " Where Name Like " & _
'                StatementX.Text
'            fraPut.ZOrder 0
'        Case 71 ' CallTrigger
'            lblPut.Caption = "CallTrigger"
'            cmbEachList(0).AddItem "TriggerNow"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 0
'            cmbEachList(0).AddItem "TriggerA"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 1
'            cmbEachList(0).AddItem "TriggerB"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 2
'            cmbEachList(0).AddItem "TriggerC"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 3
'            cmbEachList(0).AddItem "TriggerTarget"
'            cmbEachList(0).ItemData(cmbEachList(0).NewIndex) = 4
'            cmbEachList(0).Visible = True
'            cmbEachList(0).ListIndex = StatementX.B(0)
'            Text = "CallTrigger " & cmbEachList(0).List(cmbEachList(0).ListIndex)
'            fraPut.ZOrder 0
    End Select
    lstThings.List(lstThings.ListIndex) = Text
End Sub

Private Function GetFileName(FileType) As String
    On Error Resume Next
    dlgFile.CancelError = True
    dlgFile.Filter = FileType & "|All Files (*.*)|*.*"
    dlgFile.FilterIndex = 1
    dlgFile.Flags = &H2000
    dlgFile.ShowOpen
    If Err.Number = cdlCancel Then
        Exit Function
    End If
    ' Return file name
    GetFileName = dlgFile.FileTitle
End Function

Private Sub PlaySFX(PictureFile As String)
    ' Loads SFX picture and returns pointer to array
    Const PicSize = 0.5
    Const bdSFXFling = 0
    Const bdSFXStream = 1
    Const bdSFXBurstHere = 2
    Const bdSFXBurstThere = 3
    Dim MaxFrames As Integer, Speed As Integer, Animate As Integer
    Dim Multiplier As Integer
    Dim c As Integer, i As Integer, PicToLoad As Integer
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, hMem As Long, rc As Long, TransparentRGB As Long
    Dim Width As Integer, Height As Integer
    Screen.MousePointer = 11
    ' Load Bitmap
    ReadBitmapFile App.Path & "\data\graphics\effects\" & PictureFile, bmBlack, hMem, TransparentRGB
    ' Convert to Mask (pure Blue is the mask color)
    MakeMask bmBlack, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMem)
    Width = Int(bmBlack.bmiHeader.biWidth * PicSize)
    Height = Int(bmBlack.bmiHeader.biHeight * PicSize)
    picSFXPic.Width = Width
    picSFXPic.Height = Height
    rc = StretchDIBits(picSFXPic.hdc, 0, 0, Width, Height, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    picSFXPic.Refresh
    ' Paint mask to picture box
    picSFXMask.Width = Width
    picSFXMask.Height = Height
    rc = StretchDIBits(picSFXMask.hdc, 0, 0, Width, Height, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    picSFXMask.Refresh
    ' Release memory
    rc = GlobalUnlock(hMem)
    rc = GlobalFree(hMem)
    ' Set animate parameters
    MaxFrames = Least(Greatest(Int(txtPlaySFXFrames.Text), 1), 255)
    Width = (picSFXPic.Width / MaxFrames)
    Height = picSFXPic.Height
    Speed = cmbPlaySFXSpeed.ListIndex * 15 + 1
    Animate = cmbPlaySFXAnimate.ListIndex
    ' Animate to PictureBox
    picPlaySFXTest.Cls
    Select Case Animate
        Case bdSFXFling
            i = 0
            For c = 0 To 9
                picPlaySFXTest.Cls
                For i = 0 To MaxFrames - 1
                    rc = BitBlt(picPlaySFXTest.hdc, c * Width, 0, Width, Height, picSFXMask.hdc, i * Width, 0, SRCAND)
                    rc = BitBlt(picPlaySFXTest.hdc, c * Width, 0, Width, Height, picSFXPic.hdc, i * Width, 0, SRCPAINT)
                    picPlaySFXTest.Refresh
                Next i
                Sleep Speed
            Next c
        Case bdSFXStream
            i = 0
            For c = 0 To 18
                For i = 0 To MaxFrames - 1
                    rc = BitBlt(picPlaySFXTest.hdc, c * 16, 0, Width, Height, picSFXMask.hdc, i * Width, 0, SRCAND)
                    rc = BitBlt(picPlaySFXTest.hdc, c * 16, 0, Width, Height, picSFXPic.hdc, i * Width, 0, SRCPAINT)
                    picPlaySFXTest.Refresh
                Next i
                Sleep Speed / 2 + 1
            Next c
        Case bdSFXBurstHere
            i = 0
            For c = 0 To 4
                For i = 0 To MaxFrames - 1
                    rc = BitBlt(picPlaySFXTest.hdc, 0, 0, Width, Height, picSFXMask.hdc, i * Width, 0, SRCAND)
                    rc = BitBlt(picPlaySFXTest.hdc, 0, 0, Width, Height, picSFXPic.hdc, i * Width, 0, SRCPAINT)
                    Sleep Speed * 2
                    picPlaySFXTest.Refresh
                Next i
            Next c
        Case bdSFXBurstThere
            i = 0
            For c = 0 To 4
                For i = 0 To MaxFrames - 1
                    rc = BitBlt(picPlaySFXTest.hdc, 288, 0, Width, Height, picSFXMask.hdc, i * Width, 0, SRCAND)
                    rc = BitBlt(picPlaySFXTest.hdc, 288, 0, Width, Height, picSFXPic.hdc, i * Width, 0, SRCPAINT)
                    Sleep Speed * 2
                    picPlaySFXTest.Refresh
                Next i
            Next c
    End Select
    Screen.MousePointer = 0
End Sub

Private Sub btnApply_Click()
    UpdateTrigger
End Sub

Private Sub btnCancel_Click()
    Unload Me
End Sub

Private Sub btnCopy_Click()
    CopyThing
End Sub

Private Sub btnDelete_Click()
    CutThing
End Sub

Private Sub btnInsert_Click()
    InsertThing
End Sub

Private Sub btnEdit_Click()
    EditThing
End Sub

Private Sub btnOk_Click()
    UpdateTrigger
    Unload Me
End Sub

Private Sub btnBrowseCutScene_Click()
    txtCutScenePicture.Text = GetFileName("Picture Files (*.bmp)|*.bmp")
    StatementX.Text = txtCutScene.Text & "|" & txtCutScenePicture.Text
End Sub

Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub btnPlaySFX_Click()
    txtPlaySFX.Text = GetFileName("SFX Files (*.bmp)|*.bmp")
    StatementX.Text = txtPlaySFX.Text
    SetDirty True
End Sub

Private Sub btnPlaySFXTest_Click()
    PlaySFX txtPlaySFX.Text
End Sub

Private Sub btnPlayWAV_Click()
    Select Case lblPlayWAV.Caption
        Case "PlayVideo:"
            txtPlayWAV.Text = GetFileName("AVI Files (*.avi)|*.avi|MPEG Files (*.mpg)|*.mpg")
        Case "PlayMusic:"
            txtPlayWAV.Text = GetFileName("MIDI Files (*.mid)|*.mid|MP3 Files (*.mp3)|*.mp3")
        Case "PlaySound:"
            txtPlayWAV.Text = GetFileName("Wave Files (*.wav)|*.wav")
    End Select
    StatementX.Text = txtPlayWAV.Text
    SetDirty True
End Sub

Private Sub btnPlayWAVTest_Click()
    Dim FileName As String
    Screen.MousePointer = 11
    If lblPlayWAV.Caption = "PlayMusic:" Then
        modDM.PlayMusic txtPlayWAV.Text, frmMDI.Tome.LoadPath
    ElseIf lblPlayWAV.Caption = "PlaySound" Then
        modBD.PlayWAV LCase(txtPlayWAV.Text), (chkPlayWAV.Value > 0)
    End If
    Screen.MousePointer = 0
End Sub

Private Sub chkPlayWAV_Click()
    StatementX.B(0) = chkPlayWAV.Value
    SetDirty True
End Sub

Private Sub chkPut_Click()
    StatementX.B(2) = chkPut.Value
    SetDirty True
End Sub

Private Sub chkRunes_Click(Index As Integer)
    If chkRunes(Index).Value > 0 Then  ' IsChecked
        StatementX.B(6) = StatementX.B(6) Or (2 ^ Index)
    Else
        StatementX.B(6) = StatementX.B(6) And (Not (2 ^ Index))
    End If
    SetDirty True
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
            fraVariables.Caption = "Skill Points and Cost"
        Else
            For c = 1 To 6
                chkStyle(c).Enabled = True
            Next c
            cmbLasting.Visible = True
            lblSkillPoints.Visible = False
            txtSkillPoints.Visible = False
            fraVariables.Caption = "Duration"
            cmbLasting_Click
        End If
    End If
    SetDirty True
End Sub

Private Sub cmbBuyStyle_Click()
    StatementX.B(2) = cmbBuyStyle.ListIndex
    SetDirty True
End Sub


Private Sub cmbCombatTarget_Click()
    StatementX.B(0) = cmbCombatTarget.ListIndex
    SetDirty True
End Sub

Private Sub cmbContext_Click(Index As Integer)
    Dim c As Integer, i As Integer
    ' Set Evt() based on selected Context, Var based on Evt()
    Select Case Index
        Case 0, 3, 5, 6
            StatementX.B(0) = cmbContext(Index).ItemData(cmbContext(Index).ListIndex)
            c = StatementX.B(1)
        Case 1, 4
            StatementX.B(3) = cmbContext(Index).ItemData(cmbContext(Index).ListIndex)
            c = StatementX.B(4)
        Case 2
            StatementX.B(5) = cmbContext(Index).ItemData(cmbContext(Index).ListIndex)
            c = StatementX.B(6)
    End Select
    ' Find match in cmbVar
    cmbVar(Index).Clear
    SetUpVarList cmbContext(Index).ItemData(cmbContext(Index).ListIndex), cmbVar(Index)
    cmbVar(Index).ListIndex = 0
    For i = 0 To cmbVar(Index).ListCount - 1
        If cmbVar(Index).ItemData(i) = c Then
            cmbVar(Index).ListIndex = i
            Exit For
        End If
    Next i
    SetDirty True
End Sub

Private Sub cmbCutScene_Click()
    StatementX.B(0) = cmbCutScene.ListIndex
    SetDirty True
End Sub

Private Sub cmbDialogDice_Click()
    StatementX.B(2) = cmbDialogDice.ListIndex
    SetDirty True
End Sub

Private Sub cmbDialogShow_Click()
    If cmbDialogShow.ListIndex > -1 Then
        StatementX.B(0) = cmbDialogShow.ItemData(cmbDialogShow.ListIndex)
        SetDirty True
    End If
End Sub

Private Sub cmbEachList_Click(Index As Integer)
    ' Set up EachList if change
    Select Case StatementX.Statement
        Case 9, 26, 69 ' ForEach or Find
            If Index = 0 And cmbEachList(0).ListIndex > -1 Then
                cmbEachList(1).Clear
                cmbEachList(1).AddItem "EncounterNow"
                cmbEachList(1).AddItem "EncounterA"
                cmbEachList(1).AddItem "EncounterB"
                cmbEachList(1).AddItem "EncounterC"
                cmbEachList(1).AddItem "EncounterTarget"
                cmbEachList(1).AddItem "ItemNow"
                cmbEachList(1).AddItem "ItemA"
                cmbEachList(1).AddItem "ItemB"
                cmbEachList(1).AddItem "ItemC"
                cmbEachList(1).AddItem "ItemTarget"
                cmbEachList(1).AddItem "Party"
                cmbEachList(1).AddItem "TriggerNow"
                cmbEachList(1).AddItem "TriggerA"
                cmbEachList(1).AddItem "TriggerB"
                cmbEachList(1).AddItem "TriggerC"
                cmbEachList(1).AddItem "TriggerTarget"
                If cmbEachList(0).ListIndex > 2 Then
                    cmbEachList(1).AddItem "CreatureNow"
                    cmbEachList(1).AddItem "CreatureA"
                    cmbEachList(1).AddItem "CreatureB"
                    cmbEachList(1).AddItem "CreatureC"
                    cmbEachList(1).AddItem "CreatureTarget"
                End If
                StatementX.B(0) = cmbEachList(0).ListIndex
            End If
            If cmbEachList(1).ListIndex > -1 Then
                StatementX.B(1) = cmbEachList(1).ListIndex
            End If
        Case 13 ' Set
            If Index = 0 And cmbEachList(0).ListIndex > -1 Then
                cmbEachList(1).Clear
                Select Case cmbEachList(0).ListIndex
                    Case 0 To 4   ' Creatures
                        cmbEachList(1).AddItem "CreatureNow"
                        cmbEachList(1).AddItem "CreatureA"
                        cmbEachList(1).AddItem "CreatureB"
                        cmbEachList(1).AddItem "CreatureC"
                        cmbEachList(1).AddItem "CreatureTarget"
                    Case 5 To 9     ' Encounters
                        cmbEachList(1).AddItem "EncounterNow"
                        cmbEachList(1).AddItem "EncounterA"
                        cmbEachList(1).AddItem "EncounterB"
                        cmbEachList(1).AddItem "EncounterC"
                        cmbEachList(1).AddItem "EncounterTarget"
                    Case 10 To 14   ' Items
                        cmbEachList(1).AddItem "ItemNow"
                        cmbEachList(1).AddItem "ItemA"
                        cmbEachList(1).AddItem "ItemB"
                        cmbEachList(1).AddItem "ItemC"
                        cmbEachList(1).AddItem "ItemTarget"
                    Case 15 To 19     ' Tiles
                        cmbEachList(1).AddItem "TileNow"
                        cmbEachList(1).AddItem "TileA"
                        cmbEachList(1).AddItem "TileB"
                        cmbEachList(1).AddItem "TileC"
                        cmbEachList(1).AddItem "TileTarget"
                    Case 20 To 24   ' Triggers
                        cmbEachList(1).AddItem "TriggerNow"
                        cmbEachList(1).AddItem "TriggerA"
                        cmbEachList(1).AddItem "TriggerB"
                        cmbEachList(1).AddItem "TriggerC"
                        cmbEachList(1).AddItem "TriggerTarget"
                End Select
                StatementX.B(0) = cmbEachList(0).ListIndex
            End If
            If cmbEachList(1).ListIndex > -1 Then
                StatementX.B(1) = cmbEachList(1).ListIndex
            End If
        Case 17 ' Exit
            StatementX.B(0) = cmbEachList(0).ListIndex
        Case 18, 19, 20 ' CopyCreature, CopyItem, CopyTrigger
            If cmbEachList(Index).ListIndex > -1 Then
                Select Case Index
                    Case 0
                        StatementX.B(0) = cmbEachList(0).ItemData(cmbEachList(0).ListIndex)
                    Case 1
                        StatementX.B(1) = cmbEachList(1).ListIndex
                End Select
            End If
        Case 28, 29 ' CombatRollAttack, CombatRollDamage
            StatementX.B(5) = cmbEachList(2).ListIndex
        Case 31, 32, 43, 45, 57, 27 ' TargetCreature, TargetItem, CombatMove, CombatTarget, AwardExperience, CombatApplyDamage
            StatementX.B(Index) = cmbEachList(Index).ListIndex
        Case 44 ' CombatAttack
            StatementX.B(0) = cmbEachList(0).ItemData(cmbEachList(0).ListIndex)
        Case 50 ' ExecTrigger
            StatementX.B(Index) = cmbEachList(Index).ListIndex + 1
        Case 58, 65 ' MoveItem, MoveCreature
            If Index = 0 Or Index = 1 Then
                StatementX.B(Index) = cmbEachList(Index).ListIndex
            Else
                StatementX.B(3) = cmbEachList(2).ListIndex
            End If
    End Select
    SetDirty True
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

Private Sub cmbMovePartyAreas_Click()
    If cmbMovePartyAreas.ListIndex > -1 Then
        StatementX.B(2) = cmbMovePartyAreas.ItemData(cmbMovePartyAreas.ListIndex)
        SetDirty True
    End If
End Sub

Private Sub cmbMovePartyMaps_Click()
    If cmbMovePartyMaps.ListIndex > -1 Then
        StatementX.B(2) = frmMDI.Area.Index
        StatementX.B(5) = cmbMovePartyMaps.ItemData(cmbMovePartyMaps.ListIndex)
        SetDirty True
    End If
End Sub

Private Sub cmbOp_Click()
    SetDirty True
    StatementX.B(2) = cmbOp.ListIndex
End Sub

Private Sub cmbPlaySFXAnimate_Click()
    SetDirty True
    StatementX.B(1) = cmbPlaySFXAnimate.ListIndex
End Sub

Private Sub cmbPlaySFXFrom_Click()
    SetDirty True
    StatementX.B(0) = cmbPlaySFXFrom.ListIndex
End Sub

Private Sub cmbPlaySFXSpeed_Click()
    SetDirty True
    StatementX.B(2) = cmbPlaySFXSpeed.ListIndex
End Sub

Private Sub cmbRune_Click(Index As Integer)
    StatementX.B(Index) = cmbRune(Index).ListIndex
    SetDirty True
End Sub

Private Sub cmbStatement_Click()
    SetDirty True
    ChangeStatement
End Sub

Private Sub cmbTriggerType_Click()
    SetDirty True
End Sub

Private Sub cmbVar_Click(Index As Integer)
    Select Case Index
        Case 0, 3, 5, 6
            StatementX.B(1) = cmbVar(Index).ItemData(cmbVar(Index).ListIndex)
        Case 1, 4
            StatementX.B(4) = cmbVar(Index).ItemData(cmbVar(Index).ListIndex)
        Case 2
            StatementX.B(6) = cmbVar(Index).ItemData(cmbVar(Index).ListIndex)
    End Select
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
    Me.Height = 4445
    Me.Width = 6030
End Sub

Private Sub Form_Resize()
    ResizeForm
End Sub

Private Sub lstThings_Click()
    Dim c As Integer
    If tabTrigger.SelectedItem.Tag = bdStatements Then
        If StatementX.Index <> lstThings.ItemData(lstThings.ListIndex) Then
            Set StatementX = TriggerX.Statements("S" & Format(lstThings.ItemData(lstThings.ListIndex)))
            ShowStatement
        End If
    End If
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub txtCreatureName_Change()
    SetDirty True
End Sub

Private Sub txtCreatureSay_Change()
    SetDirty True
End Sub

Private Sub txtCutScene_Change()
    SetDirty True
End Sub

Private Sub txtCutScene_LostFocus()
    StatementX.Text = txtCutScene.Text & "|" & txtCutScenePicture.Text
End Sub

Private Sub txtCutScenePicture_Change()
    SetDirty True
End Sub

Private Sub txtCutScenePicture_LostFocus()
    StatementX.Text = txtCutScene.Text & "|" & txtCutScenePicture.Text
End Sub

Private Sub txtDialogDiceCreature_Change()
    SetDirty True
End Sub

Private Sub txtDialogDiceCreature_LostFocus()
    StatementX.Text = txtDialogDiceCreature.Text & "|" & txtDialogDiceSays.Text
End Sub

Private Sub txtDialogDiceSays_Change()
    SetDirty True
End Sub

Private Sub txtDialogDiceSays_LostFocus()
    StatementX.Text = txtDialogDiceCreature.Text & "|" & txtDialogDiceSays.Text
End Sub

Private Sub txtIfText_Change()
    SetDirty True
End Sub

Private Sub txtIfText_LostFocus()
    StatementX.Text = txtIfText.Text
End Sub

Private Sub txtMovePartyMapName_LostFocus()
    StatementX.Text = txtMovePartyMapName.Text
End Sub

Private Sub txtPlaySFXFrames_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtPlaySFXFrames_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtPut_Change()
    SetDirty True
End Sub

Private Sub txtPut_LostFocus()
    StatementX.Text = txtPut.Text
End Sub

Private Sub txtQuestDetails_Change()
    SetDirty True
End Sub

Private Sub txtQuestDetails_LostFocus()
    StatementX.Text = txtQuestName.Text & "|" & txtQuestDetails.Text
End Sub

Private Sub txtQuestName_Change()
    SetDirty True
End Sub

Private Sub txtQuestName_LostFocus()
    Select Case StatementX.Statement
        Case 67 ' TargetEncounter
            StatementX.Text = txtQuestName.Text
        Case Else
            StatementX.Text = txtQuestName.Text & "|" & txtQuestDetails.Text
    End Select
End Sub

Private Sub txtSkillPoints_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtTurns_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtTurns_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtComments_Change()
    SetDirty True
End Sub

Private Sub tabTrigger_Click()
    Select Case tabTrigger.SelectedItem.Tag
        Case bdGeneral
            CollapseDetails False
            fraTrigger(0).ZOrder 0
        Case bdStatements
            CollapseDetails TriggerStatementState
            fraTrigger(1).ZOrder 0
            ListStatements
            lstThings.Visible = True
        Case bdCreatures
            CollapseDetails False
            fraTrigger(1).ZOrder 0
            ListCreatures
        Case bdItems
            CollapseDetails False
            fraTrigger(1).ZOrder 0
            ListItems
        Case bdTriggers
            CollapseDetails False
            fraTrigger(1).ZOrder 0
            ListTriggers
    End Select
End Sub

Private Sub txtCreatureName_LostFocus()
    StatementX.Text = txtCreatureName.Text & "|" & txtCreatureSay.Text
End Sub

Private Sub txtCreatureSay_LostFocus()
    StatementX.Text = txtCreatureName.Text & "|" & txtCreatureSay.Text
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub

Private Sub txtSkillPoints_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtPlaySFX_LostFocus()
    StatementX.Text = txtPlaySFX.Text
End Sub

Private Sub txtPlaySFXFrames_LostFocus()
    StatementX.B(3) = Least(Greatest(CInt(txtPlaySFXFrames.Text), 1), 255)
End Sub

Private Sub txtPlayWAV_Change()
    SetDirty True
End Sub

Private Sub txtPlayWAV_LostFocus()
    StatementX.Text = txtPlayWAV.Text
End Sub
