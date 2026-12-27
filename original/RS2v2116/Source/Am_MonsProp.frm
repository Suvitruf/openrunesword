VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmMonsProp 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Creature Properties"
   ClientHeight    =   4230
   ClientLeft      =   45
   ClientTop       =   360
   ClientWidth     =   5895
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   ScaleHeight     =   282
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   393
   Begin VB.Frame fraMonsProp 
      BorderStyle     =   0  'None
      Height          =   3225
      Index           =   0
      Left            =   120
      TabIndex        =   4
      Top             =   420
      Width           =   5655
      Begin VB.Frame fraMonsPic 
         Caption         =   "Picture"
         Height          =   3165
         Left            =   3660
         TabIndex        =   43
         Top             =   0
         Width           =   1935
         Begin VB.CommandButton btnPortrait 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Portrait"
            Height          =   315
            Left            =   165
            TabIndex        =   161
            Top             =   285
            Width           =   1635
         End
         Begin VB.PictureBox picCreature 
            AutoRedraw      =   -1  'True
            BackColor       =   &H00808080&
            Height          =   2055
            Left            =   165
            ScaleHeight     =   133
            ScaleMode       =   3  'Pixel
            ScaleWidth      =   105
            TabIndex        =   44
            Top             =   630
            Width           =   1635
            Begin VB.Shape shpFace 
               BorderColor     =   &H0000FFFF&
               BorderWidth     =   2
               Height          =   480
               Left            =   480
               Top             =   360
               Width           =   390
            End
         End
         Begin VB.CommandButton btnBrowseRight 
            Caption         =   ">"
            Height          =   315
            Left            =   1530
            TabIndex        =   159
            Top             =   2745
            Width           =   285
         End
         Begin VB.CommandButton btnBrowseLeft 
            Caption         =   "<"
            Height          =   315
            Left            =   120
            TabIndex        =   158
            Top             =   2745
            Width           =   285
         End
         Begin VB.CommandButton btnBrowse 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Browse..."
            Height          =   315
            Left            =   420
            TabIndex        =   157
            Top             =   2745
            Width           =   1095
         End
      End
      Begin VB.Frame Frame1 
         Caption         =   "Description"
         Height          =   3165
         Left            =   60
         TabIndex        =   5
         Top             =   0
         Width           =   3495
         Begin VB.CheckBox chkIsMale 
            Caption         =   "Male?"
            Height          =   195
            Left            =   2700
            TabIndex        =   160
            Top             =   270
            Width           =   735
         End
         Begin VB.CheckBox chkIsInanimate 
            Caption         =   "Inanimate?"
            Height          =   195
            Left            =   120
            TabIndex        =   154
            Top             =   2340
            Width           =   1245
         End
         Begin VB.TextBox txtSkillPoints 
            Height          =   285
            Left            =   2985
            MaxLength       =   3
            TabIndex        =   83
            Text            =   "99999"
            Top             =   915
            Width           =   375
         End
         Begin VB.TextBox txtExperiencePoints 
            Height          =   285
            Left            =   1635
            MaxLength       =   7
            TabIndex        =   81
            Text            =   "9999900"
            Top             =   915
            Width           =   735
         End
         Begin VB.TextBox txtLevel 
            Height          =   285
            Left            =   675
            MaxLength       =   3
            TabIndex        =   79
            Text            =   "999"
            Top             =   915
            Width           =   375
         End
         Begin VB.CheckBox chkRequiredInTome 
            Caption         =   "Locked in Tome?"
            Height          =   195
            Left            =   1560
            TabIndex        =   78
            Top             =   2835
            Width           =   1545
         End
         Begin VB.CheckBox chkFriend 
            Caption         =   "Friendly?"
            Height          =   195
            Left            =   120
            TabIndex        =   77
            Top             =   2835
            Width           =   945
         End
         Begin VB.CheckBox chkOnAdventure 
            Caption         =   "Not in Roster?"
            Height          =   195
            Left            =   780
            TabIndex        =   76
            Top             =   270
            Width           =   1335
         End
         Begin VB.TextBox txtRace 
            Height          =   285
            Left            =   2160
            TabIndex        =   63
            Text            =   "123456789012345678901234567890"
            Top             =   510
            Width           =   1215
         End
         Begin VB.CheckBox chkGuard 
            Caption         =   "Prevent Search?"
            Height          =   195
            Left            =   1560
            TabIndex        =   62
            Top             =   2595
            Width           =   1725
         End
         Begin VB.CheckBox chkAgressive 
            Caption         =   "Can't Ignore?"
            Height          =   195
            Left            =   120
            TabIndex        =   61
            Top             =   2595
            Width           =   1245
         End
         Begin VB.CheckBox chkDMControlled 
            Caption         =   "Computer Controlled?"
            Height          =   195
            Left            =   1560
            TabIndex        =   58
            Top             =   2340
            Width           =   1815
         End
         Begin VB.TextBox txtName 
            Height          =   285
            Left            =   120
            TabIndex        =   7
            Text            =   "123456789012345678901234567890"
            Top             =   510
            Width           =   1935
         End
         Begin VB.TextBox txtComments 
            Height          =   705
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   6
            Text            =   "Am_MonsProp.frx":0000
            Top             =   1530
            Width           =   3255
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "SkillPts"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   4
            Left            =   2415
            TabIndex        =   84
            Top             =   960
            Width           =   555
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "ExpPts"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   17
            Left            =   1095
            TabIndex        =   82
            Top             =   960
            Width           =   555
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "ExpLvl"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   9
            Left            =   135
            TabIndex        =   80
            Top             =   960
            Width           =   555
         End
         Begin VB.Label lblRace 
            Caption         =   "Race"
            Height          =   195
            Index           =   0
            Left            =   2160
            TabIndex        =   64
            Top             =   270
            Width           =   615
         End
         Begin VB.Label lblName 
            Caption         =   "Name"
            Height          =   195
            Index           =   1
            Left            =   135
            TabIndex        =   9
            Top             =   270
            Width           =   615
         End
         Begin VB.Label Label1 
            Caption         =   "Comments"
            Height          =   195
            Index           =   21
            Left            =   120
            TabIndex        =   8
            Top             =   1290
            Width           =   1215
         End
      End
   End
   Begin VB.Frame fraMonsProp 
      BorderStyle     =   0  'None
      Caption         =   "Frame3"
      Height          =   3255
      Index           =   2
      Left            =   120
      TabIndex        =   10
      Top             =   420
      Width           =   5655
      Begin VB.Frame Frame3 
         Caption         =   "Resistance Bonus"
         Height          =   3135
         Left            =   3270
         TabIndex        =   129
         Top             =   0
         Width           =   2325
         Begin VB.ComboBox cmbResistance 
            Height          =   315
            Index           =   7
            Left            =   660
            Style           =   2  'Dropdown List
            TabIndex        =   137
            Top             =   2670
            Width           =   1515
         End
         Begin VB.ComboBox cmbResistance 
            Height          =   315
            Index           =   6
            Left            =   660
            Style           =   2  'Dropdown List
            TabIndex        =   136
            Top             =   2340
            Width           =   1515
         End
         Begin VB.ComboBox cmbResistance 
            Height          =   315
            Index           =   5
            Left            =   660
            Style           =   2  'Dropdown List
            TabIndex        =   135
            Top             =   2010
            Width           =   1515
         End
         Begin VB.ComboBox cmbResistance 
            Height          =   315
            Index           =   4
            Left            =   660
            Style           =   2  'Dropdown List
            TabIndex        =   134
            Top             =   1680
            Width           =   1515
         End
         Begin VB.ComboBox cmbResistance 
            Height          =   315
            Index           =   3
            Left            =   660
            Style           =   2  'Dropdown List
            TabIndex        =   133
            Top             =   1350
            Width           =   1515
         End
         Begin VB.ComboBox cmbResistance 
            Height          =   315
            Index           =   2
            Left            =   660
            Style           =   2  'Dropdown List
            TabIndex        =   132
            Top             =   1020
            Width           =   1515
         End
         Begin VB.ComboBox cmbResistance 
            Height          =   315
            Index           =   1
            Left            =   660
            Style           =   2  'Dropdown List
            TabIndex        =   131
            Top             =   690
            Width           =   1515
         End
         Begin VB.ComboBox cmbResistance 
            Height          =   315
            Index           =   0
            Left            =   660
            Style           =   2  'Dropdown List
            TabIndex        =   130
            Top             =   360
            Width           =   1515
         End
         Begin VB.Label lblWeakness 
            Alignment       =   1  'Right Justify
            Caption         =   "Sharp"
            Height          =   195
            Index           =   7
            Left            =   150
            TabIndex        =   145
            Top             =   450
            Width           =   435
         End
         Begin VB.Label lblWeakness 
            Alignment       =   1  'Right Justify
            Caption         =   "Blunt"
            Height          =   255
            Index           =   6
            Left            =   150
            TabIndex        =   144
            Top             =   750
            Width           =   435
         End
         Begin VB.Label lblWeakness 
            Alignment       =   1  'Right Justify
            Caption         =   "Mind"
            Height          =   255
            Index           =   5
            Left            =   150
            TabIndex        =   143
            Top             =   2730
            Width           =   435
         End
         Begin VB.Label lblWeakness 
            Alignment       =   1  'Right Justify
            Caption         =   "Magic"
            Height          =   255
            Index           =   4
            Left            =   75
            TabIndex        =   142
            Top             =   2400
            Width           =   555
         End
         Begin VB.Label lblWeakness 
            Alignment       =   1  'Right Justify
            Caption         =   "Good"
            Height          =   255
            Index           =   3
            Left            =   150
            TabIndex        =   141
            Top             =   2070
            Width           =   435
         End
         Begin VB.Label lblWeakness 
            Alignment       =   1  'Right Justify
            Caption         =   "Evil"
            Height          =   255
            Index           =   2
            Left            =   150
            TabIndex        =   140
            Top             =   1740
            Width           =   435
         End
         Begin VB.Label lblWeakness 
            Alignment       =   1  'Right Justify
            Caption         =   "Fire"
            Height          =   255
            Index           =   1
            Left            =   150
            TabIndex        =   139
            Top             =   1410
            Width           =   435
         End
         Begin VB.Label lblWeakness 
            Alignment       =   1  'Right Justify
            Caption         =   "Cold"
            Height          =   255
            Index           =   0
            Left            =   150
            TabIndex        =   138
            Top             =   1080
            Width           =   435
         End
      End
      Begin VB.Frame Frame4 
         Caption         =   "Armor"
         Height          =   3150
         Left            =   60
         TabIndex        =   11
         Top             =   0
         Width           =   3105
         Begin VB.ComboBox cmbArmor 
            Height          =   315
            Index           =   7
            Left            =   285
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   119
            Top             =   2715
            Width           =   1095
         End
         Begin VB.TextBox txtAR 
            Height          =   285
            Index           =   7
            Left            =   1440
            MaxLength       =   3
            TabIndex        =   118
            Text            =   "999"
            Top             =   2730
            Width           =   375
         End
         Begin VB.ComboBox cmbArmor 
            Height          =   315
            Index           =   6
            Left            =   285
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   116
            Top             =   2385
            Width           =   1095
         End
         Begin VB.TextBox txtAR 
            Height          =   285
            Index           =   6
            Left            =   1440
            MaxLength       =   3
            TabIndex        =   115
            Text            =   "999"
            Top             =   2400
            Width           =   375
         End
         Begin VB.ComboBox cmbArmor 
            Height          =   315
            Index           =   5
            Left            =   285
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   113
            Top             =   2055
            Width           =   1095
         End
         Begin VB.TextBox txtAR 
            Height          =   285
            Index           =   5
            Left            =   1440
            MaxLength       =   3
            TabIndex        =   112
            Text            =   "999"
            Top             =   2070
            Width           =   375
         End
         Begin VB.ComboBox cmbArmor 
            Height          =   315
            Index           =   4
            Left            =   285
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   110
            Top             =   1725
            Width           =   1095
         End
         Begin VB.TextBox txtAR 
            Height          =   285
            Index           =   4
            Left            =   1440
            MaxLength       =   3
            TabIndex        =   109
            Text            =   "999"
            Top             =   1755
            Width           =   375
         End
         Begin VB.ComboBox cmbArmor 
            Height          =   315
            Index           =   3
            Left            =   285
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   107
            Top             =   1395
            Width           =   1095
         End
         Begin VB.TextBox txtAR 
            Height          =   285
            Index           =   3
            Left            =   1440
            MaxLength       =   3
            TabIndex        =   106
            Text            =   "999"
            Top             =   1425
            Width           =   375
         End
         Begin VB.ComboBox cmbArmor 
            Height          =   315
            Index           =   2
            Left            =   285
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   104
            Top             =   1065
            Width           =   1095
         End
         Begin VB.TextBox txtAR 
            Height          =   285
            Index           =   2
            Left            =   1440
            MaxLength       =   3
            TabIndex        =   103
            Text            =   "999"
            Top             =   1095
            Width           =   375
         End
         Begin VB.ComboBox cmbArmor 
            Height          =   315
            Index           =   1
            Left            =   285
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   101
            Top             =   750
            Width           =   1095
         End
         Begin VB.TextBox txtAR 
            Height          =   285
            Index           =   1
            Left            =   1440
            MaxLength       =   3
            TabIndex        =   100
            Text            =   "999"
            Top             =   780
            Width           =   375
         End
         Begin VB.ComboBox cmbArmor 
            Height          =   315
            Index           =   0
            Left            =   285
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   95
            Top             =   435
            Width           =   1095
         End
         Begin VB.TextBox txtAR 
            Height          =   285
            Index           =   0
            Left            =   1440
            MaxLength       =   3
            TabIndex        =   12
            Text            =   "999"
            Top             =   450
            Width           =   375
         End
         Begin VB.Label lblArmor 
            Caption         =   "%"
            Height          =   195
            Index           =   26
            Left            =   1830
            TabIndex        =   153
            Top             =   2820
            Width           =   135
         End
         Begin VB.Label lblArmor 
            Caption         =   "%"
            Height          =   195
            Index           =   25
            Left            =   1830
            TabIndex        =   152
            Top             =   2460
            Width           =   135
         End
         Begin VB.Label lblArmor 
            Caption         =   "%"
            Height          =   195
            Index           =   24
            Left            =   1830
            TabIndex        =   151
            Top             =   2130
            Width           =   135
         End
         Begin VB.Label lblArmor 
            Caption         =   "%"
            Height          =   195
            Index           =   23
            Left            =   1830
            TabIndex        =   150
            Top             =   1830
            Width           =   135
         End
         Begin VB.Label lblArmor 
            Caption         =   "%"
            Height          =   195
            Index           =   22
            Left            =   1830
            TabIndex        =   149
            Top             =   1500
            Width           =   135
         End
         Begin VB.Label lblArmor 
            Caption         =   "%"
            Height          =   195
            Index           =   21
            Left            =   1830
            TabIndex        =   148
            Top             =   1140
            Width           =   135
         End
         Begin VB.Label lblArmor 
            Caption         =   "%"
            Height          =   195
            Index           =   20
            Left            =   1830
            TabIndex        =   147
            Top             =   840
            Width           =   135
         End
         Begin VB.Label lblArmor 
            Caption         =   "%"
            Height          =   195
            Index           =   19
            Left            =   1830
            TabIndex        =   146
            Top             =   510
            Width           =   135
         End
         Begin VB.Label lblArmor 
            Alignment       =   2  'Center
            Caption         =   "8"
            Height          =   195
            Index           =   18
            Left            =   60
            TabIndex        =   128
            Top             =   2775
            Width           =   210
         End
         Begin VB.Label lblArmor 
            Alignment       =   2  'Center
            Caption         =   "7"
            Height          =   195
            Index           =   17
            Left            =   60
            TabIndex        =   127
            Top             =   2445
            Width           =   210
         End
         Begin VB.Label lblArmor 
            Alignment       =   2  'Center
            Caption         =   "6"
            Height          =   195
            Index           =   16
            Left            =   60
            TabIndex        =   126
            Top             =   2115
            Width           =   210
         End
         Begin VB.Label lblArmor 
            Alignment       =   2  'Center
            Caption         =   "5"
            Height          =   195
            Index           =   15
            Left            =   60
            TabIndex        =   125
            Top             =   1785
            Width           =   210
         End
         Begin VB.Label lblArmor 
            Alignment       =   2  'Center
            Caption         =   "4"
            Height          =   195
            Index           =   14
            Left            =   60
            TabIndex        =   124
            Top             =   1455
            Width           =   210
         End
         Begin VB.Label lblArmor 
            Alignment       =   2  'Center
            Caption         =   "3"
            Height          =   195
            Index           =   13
            Left            =   60
            TabIndex        =   123
            Top             =   1125
            Width           =   210
         End
         Begin VB.Label lblArmor 
            Alignment       =   2  'Center
            Caption         =   "2"
            Height          =   195
            Index           =   12
            Left            =   60
            TabIndex        =   122
            Top             =   810
            Width           =   210
         End
         Begin VB.Label lblArmor 
            Alignment       =   2  'Center
            Caption         =   "1"
            Height          =   195
            Index           =   11
            Left            =   60
            TabIndex        =   121
            Top             =   495
            Width           =   210
         End
         Begin VB.Label lblArmor 
            Caption         =   "<None>"
            Height          =   195
            Index           =   10
            Left            =   2115
            TabIndex        =   120
            Top             =   2775
            Width           =   855
         End
         Begin VB.Label lblArmor 
            Caption         =   "Helm"
            Height          =   195
            Index           =   9
            Left            =   2115
            TabIndex        =   117
            Top             =   2445
            Width           =   855
         End
         Begin VB.Label lblArmor 
            Caption         =   "Shield"
            Height          =   195
            Index           =   8
            Left            =   2115
            TabIndex        =   114
            Top             =   2115
            Width           =   855
         End
         Begin VB.Label lblArmor 
            Caption         =   "Shield"
            Height          =   195
            Index           =   7
            Left            =   2115
            TabIndex        =   111
            Top             =   1785
            Width           =   855
         End
         Begin VB.Label lblArmor 
            Caption         =   "Body Armor"
            Height          =   195
            Index           =   6
            Left            =   2115
            TabIndex        =   108
            Top             =   1455
            Width           =   855
         End
         Begin VB.Label lblArmor 
            Caption         =   "Body Armor"
            Height          =   195
            Index           =   5
            Left            =   2115
            TabIndex        =   105
            Top             =   1125
            Width           =   855
         End
         Begin VB.Label lblArmor 
            Caption         =   "Body Armor"
            Height          =   195
            Index           =   4
            Left            =   2115
            TabIndex        =   102
            Top             =   810
            Width           =   855
         End
         Begin VB.Label lblArmor 
            Caption         =   "Body Armor"
            Height          =   195
            Index           =   3
            Left            =   2115
            TabIndex        =   99
            Top             =   495
            Width           =   855
         End
         Begin VB.Label lblArmor 
            Caption         =   "Covered By"
            Height          =   195
            Index           =   2
            Left            =   2100
            TabIndex        =   98
            Top             =   210
            Width           =   900
         End
         Begin VB.Label lblArmor 
            Caption         =   "Body Type"
            Height          =   195
            Index           =   0
            Left            =   285
            TabIndex        =   97
            Top             =   210
            Width           =   885
         End
         Begin VB.Label lblArmor 
            Caption         =   "Resistance"
            Height          =   195
            Index           =   1
            Left            =   1170
            TabIndex        =   96
            Top             =   210
            Width           =   795
         End
      End
   End
   Begin VB.Frame fraMonsProp 
      BorderStyle     =   0  'None
      Caption         =   "Frame5"
      Height          =   3255
      Index           =   1
      Left            =   120
      TabIndex        =   13
      Top             =   420
      Width           =   5655
      Begin VB.ComboBox cmbCombatRank 
         Height          =   315
         Left            =   3840
         Style           =   2  'Dropdown List
         TabIndex        =   155
         Top             =   2700
         Width           =   1755
      End
      Begin VB.Frame Frame9 
         Caption         =   "Vices"
         Height          =   1455
         Left            =   3810
         TabIndex        =   45
         Top             =   960
         Width           =   1785
         Begin VB.TextBox txtGreed 
            Height          =   285
            Left            =   705
            MaxLength       =   3
            TabIndex        =   51
            Text            =   "255"
            Top             =   1035
            Width           =   375
         End
         Begin VB.TextBox txtLust 
            Height          =   285
            Left            =   1245
            MaxLength       =   3
            TabIndex        =   50
            Text            =   "255"
            Top             =   1035
            Width           =   375
         End
         Begin VB.TextBox txtLunacy 
            Height          =   285
            Left            =   165
            MaxLength       =   3
            TabIndex        =   49
            Text            =   "255"
            Top             =   435
            Width           =   375
         End
         Begin VB.TextBox txtPride 
            Height          =   285
            Left            =   165
            MaxLength       =   3
            TabIndex        =   48
            Text            =   "255"
            Top             =   1035
            Width           =   375
         End
         Begin VB.TextBox txtWrath 
            Height          =   285
            Left            =   1245
            MaxLength       =   3
            TabIndex        =   47
            Text            =   "255"
            Top             =   435
            Width           =   375
         End
         Begin VB.TextBox txtRevelry 
            Height          =   285
            Left            =   690
            MaxLength       =   3
            TabIndex        =   46
            Text            =   "255"
            Top             =   435
            Width           =   375
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Greed"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   16
            Left            =   645
            TabIndex        =   57
            Top             =   795
            Width           =   495
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Lust"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   14
            Left            =   1185
            TabIndex        =   56
            Top             =   795
            Width           =   495
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Luncy"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   13
            Left            =   105
            TabIndex        =   55
            Top             =   195
            Width           =   495
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Pride"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   12
            Left            =   105
            TabIndex        =   54
            Top             =   795
            Width           =   495
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Wrath"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   11
            Left            =   1185
            TabIndex        =   53
            Top             =   195
            Width           =   495
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Revlry"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   10
            Left            =   645
            TabIndex        =   52
            Top             =   195
            Width           =   495
         End
      End
      Begin VB.Frame Frame6 
         Caption         =   "Family"
         Height          =   2055
         Left            =   60
         TabIndex        =   21
         Top             =   960
         Width           =   2295
         Begin VB.CheckBox chkFamily 
            Caption         =   "Magical"
            Height          =   195
            Index           =   9
            Left            =   1200
            TabIndex        =   31
            Top             =   1560
            Width           =   915
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Undead"
            Height          =   195
            Index           =   7
            Left            =   1200
            TabIndex        =   30
            Top             =   960
            Width           =   915
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Aquatic"
            Height          =   195
            Index           =   8
            Left            =   1200
            TabIndex        =   29
            Top             =   1260
            Width           =   915
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Bird"
            Height          =   195
            Index           =   6
            Left            =   1200
            TabIndex        =   28
            Top             =   660
            Width           =   795
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Blob"
            Height          =   195
            Index           =   3
            Left            =   180
            TabIndex        =   27
            Top             =   1260
            Width           =   675
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Insect"
            Height          =   195
            Index           =   2
            Left            =   180
            TabIndex        =   26
            Top             =   960
            Width           =   1035
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Reptile"
            Height          =   195
            Index           =   1
            Left            =   180
            TabIndex        =   25
            Top             =   660
            Width           =   1035
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Sentient"
            Height          =   195
            Index           =   0
            Left            =   180
            TabIndex        =   24
            Top             =   360
            Width           =   975
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Plant"
            Height          =   195
            Index           =   5
            Left            =   1200
            TabIndex        =   23
            Top             =   360
            Width           =   795
         End
         Begin VB.CheckBox chkFamily 
            Caption         =   "Animal"
            Height          =   195
            Index           =   4
            Left            =   180
            TabIndex        =   22
            Top             =   1560
            Width           =   795
         End
      End
      Begin VB.Frame fraSize 
         Caption         =   "Size"
         Height          =   2055
         Left            =   2460
         TabIndex        =   15
         Top             =   960
         Width           =   1245
         Begin VB.CheckBox chkSize 
            Caption         =   "Tiny"
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   20
            Top             =   360
            Width           =   915
         End
         Begin VB.CheckBox chkSize 
            Caption         =   "Small"
            Height          =   195
            Index           =   1
            Left            =   120
            TabIndex        =   19
            Top             =   660
            Width           =   915
         End
         Begin VB.CheckBox chkSize 
            Caption         =   "Medium"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   18
            Top             =   960
            Width           =   915
         End
         Begin VB.CheckBox chkSize 
            Caption         =   "Large"
            Height          =   195
            Index           =   3
            Left            =   120
            TabIndex        =   17
            Top             =   1260
            Width           =   915
         End
         Begin VB.CheckBox chkSize 
            Caption         =   "Huge"
            Height          =   195
            Index           =   4
            Left            =   120
            TabIndex        =   16
            Top             =   1560
            Width           =   915
         End
      End
      Begin VB.Frame Frame5 
         Caption         =   "General"
         Height          =   915
         Left            =   60
         TabIndex        =   14
         Top             =   0
         Width           =   5550
         Begin VB.TextBox txtActionPts 
            Enabled         =   0   'False
            Height          =   285
            Left            =   4815
            MaxLength       =   3
            TabIndex        =   93
            Text            =   "255"
            Top             =   480
            Width           =   375
         End
         Begin VB.TextBox txtMovement 
            Enabled         =   0   'False
            Height          =   285
            Left            =   4035
            MaxLength       =   3
            TabIndex        =   91
            Text            =   "255"
            Top             =   480
            Width           =   375
         End
         Begin VB.TextBox txtWill 
            Height          =   285
            Left            =   3105
            MaxLength       =   3
            TabIndex        =   87
            Text            =   "255"
            Top             =   480
            Width           =   375
         End
         Begin VB.TextBox txtAgility 
            Height          =   285
            Left            =   2565
            MaxLength       =   3
            TabIndex        =   86
            Text            =   "255"
            Top             =   480
            Width           =   375
         End
         Begin VB.TextBox txtStrength 
            Height          =   285
            Left            =   2025
            MaxLength       =   3
            TabIndex        =   85
            Text            =   "255"
            Top             =   480
            Width           =   375
         End
         Begin VB.TextBox txtEternium 
            Height          =   285
            Left            =   1245
            MaxLength       =   3
            TabIndex        =   65
            Text            =   "999"
            Top             =   480
            Visible         =   0   'False
            Width           =   375
         End
         Begin VB.TextBox txtHPNow 
            Height          =   285
            Left            =   150
            MaxLength       =   3
            TabIndex        =   41
            Text            =   "255"
            Top             =   480
            Width           =   375
         End
         Begin VB.TextBox txtHPMax 
            Height          =   285
            Left            =   645
            MaxLength       =   3
            TabIndex        =   40
            Text            =   "255"
            Top             =   480
            Width           =   375
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Action Pts"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   8
            Left            =   4545
            TabIndex        =   94
            Top             =   240
            Width           =   975
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "MoveCost"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   0
            Left            =   3795
            TabIndex        =   92
            Top             =   240
            Width           =   735
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Intel"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   7
            Left            =   3045
            TabIndex        =   90
            Top             =   240
            Width           =   435
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Agility"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   6
            Left            =   2505
            TabIndex        =   89
            Top             =   240
            Width           =   495
         End
         Begin VB.Label Label1 
            Alignment       =   2  'Center
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Strgth"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   5
            Left            =   1965
            TabIndex        =   88
            Top             =   240
            Width           =   495
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "/"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   3
            Left            =   540
            TabIndex        =   67
            Top             =   540
            Width           =   75
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Eternium"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   1
            Left            =   1125
            TabIndex        =   66
            Top             =   240
            Visible         =   0   'False
            Width           =   675
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Health"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   2
            Left            =   330
            TabIndex        =   42
            Top             =   240
            Width           =   525
         End
      End
      Begin VB.Label Label2 
         Caption         =   "Combat Rank"
         Height          =   195
         Left            =   3840
         TabIndex        =   156
         Top             =   2460
         Width           =   1635
      End
   End
   Begin VB.Frame fraMonsProp 
      BorderStyle     =   0  'None
      Height          =   3225
      Index           =   4
      Left            =   120
      TabIndex        =   68
      Top             =   420
      Width           =   5595
      Begin VB.Frame Frame7 
         Caption         =   "Sounds"
         Height          =   1215
         Left            =   60
         TabIndex        =   71
         Top             =   1680
         Width           =   4275
         Begin VB.CheckBox chkWAV 
            Caption         =   "One Time Only?"
            Height          =   195
            Left            =   2640
            TabIndex        =   75
            Top             =   780
            Width           =   1515
         End
         Begin VB.CommandButton btnPlayWAV 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Play"
            Height          =   315
            Left            =   1380
            TabIndex        =   74
            Top             =   720
            Width           =   1095
         End
         Begin VB.CommandButton btnBrowseWAV 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Browse..."
            Height          =   315
            Left            =   120
            TabIndex        =   73
            Top             =   720
            Width           =   1095
         End
         Begin VB.ComboBox cmbWAV 
            Height          =   315
            Left            =   120
            TabIndex        =   72
            Text            =   "Combo1"
            Top             =   240
            Width           =   4035
         End
      End
      Begin VB.ListBox lstWAV 
         Height          =   1230
         ItemData        =   "Am_MonsProp.frx":0036
         Left            =   60
         List            =   "Am_MonsProp.frx":0046
         TabIndex        =   70
         Top             =   360
         Width           =   4275
      End
      Begin VB.Label lblWAV 
         Caption         =   "Events"
         Height          =   195
         Index           =   0
         Left            =   60
         TabIndex        =   69
         Top             =   60
         Width           =   615
      End
   End
   Begin VB.Frame fraMonsProp 
      BorderStyle     =   0  'None
      Height          =   3225
      Index           =   3
      Left            =   120
      TabIndex        =   32
      Top             =   420
      Width           =   5595
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Height          =   315
         Left            =   4500
         TabIndex        =   60
         Top             =   1800
         Width           =   1095
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Height          =   315
         Left            =   4500
         TabIndex        =   59
         Top             =   1380
         Width           =   1095
      End
      Begin VB.ListBox lstThings 
         Height          =   2790
         Left            =   60
         TabIndex        =   36
         Top             =   360
         Width           =   4335
      End
      Begin VB.CommandButton btnEdit 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Edit..."
         Height          =   315
         Left            =   4500
         TabIndex        =   35
         Top             =   2400
         Width           =   1095
      End
      Begin VB.CommandButton btnInsert 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "New"
         Height          =   315
         Left            =   4500
         TabIndex        =   34
         Top             =   360
         Width           =   1095
      End
      Begin VB.CommandButton btnCut 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Cut"
         Height          =   315
         Left            =   4500
         TabIndex        =   33
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label lblAttached 
         Caption         =   "Events Attached to Encounter"
         Height          =   195
         Left            =   60
         TabIndex        =   37
         Top             =   60
         Width           =   4335
      End
   End
   Begin VB.PictureBox picMask 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   1215
      Left            =   1380
      ScaleHeight     =   1215
      ScaleWidth      =   1335
      TabIndex        =   39
      Top             =   4410
      Width           =   1335
   End
   Begin VB.PictureBox picMons 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   1215
      Left            =   60
      ScaleHeight     =   1215
      ScaleWidth      =   1215
      TabIndex        =   38
      Top             =   4410
      Width           =   1215
   End
   Begin MSComDlg.CommonDialog dlgFile 
      Left            =   30
      Top             =   3780
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3540
      TabIndex        =   2
      Top             =   3840
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2340
      TabIndex        =   1
      Top             =   3840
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
      Top             =   3840
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabMonsProp 
      Height          =   3675
      Left            =   60
      TabIndex        =   3
      Top             =   60
      Width           =   5775
      _ExtentX        =   10186
      _ExtentY        =   6482
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   7
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Stats"
            Key             =   ""
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Resistance"
            Key             =   ""
            Object.Tag             =   "3"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab4 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Sounds"
            Key             =   ""
            Object.Tag             =   "7"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab5 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Items"
            Key             =   ""
            Object.Tag             =   "4"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab6 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Talk"
            Key             =   ""
            Object.Tag             =   "5"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab7 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Triggers"
            Key             =   ""
            Object.Tag             =   "6"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmMonsProp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim CreatureX As Creature
Dim Dirty As Integer

Dim PictureStyle As Integer
Dim TmpPictureFile As String
Dim TmpFaceLeft As Integer
Dim TmpFaceTop As Integer
Dim PictureDir As String
Dim TmpPortraitFile As String
Dim PortraitDir As String

Dim TmpWAV(3) As String
Dim TmpWAVFlag(3) As Integer

Dim Size As Double
Dim MouseDown As Integer

Const bdGeneral = 1
Const bdType = 2
Const bdArmor = 3
Const bdItems = 4
Const bdConversations = 5
Const bdTriggers = 6
Const bdSounds = 7
Const bdWeakness = 8

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabMonsProp.SelectedItem.Tag
            Case bdConversations
                frmMDI.EditProperties Me.Tag & "C" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTriggers
                frmMDI.EditProperties Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditProperties Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub InsertThing()
    Dim TriggerX As Trigger
    Select Case tabMonsProp.SelectedItem.Tag
        Case bdConversations
            frmMDI.EditAdd Me.Tag, bdEditConvo
        Case bdTriggers
            frmMDI.EditAdd Me.Tag, bdEditTrigger
        Case bdItems
            frmMDI.EditAdd Me.Tag, bdEditItem
    End Select
End Sub

Private Sub CutThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabMonsProp.SelectedItem.Tag
            Case bdConversations
                frmMDI.EditCut Me.Tag & "C" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTriggers
                frmMDI.EditCut Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
             Case bdItems
                frmMDI.EditCut Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub CopyThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabMonsProp.SelectedItem.Tag
            Case bdTriggers
                frmMDI.EditCopy Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdConversations
                frmMDI.EditCopy Me.Tag & "C" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCopy Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
        End Select
        btnPaste.Enabled = True
    End If
End Sub

Private Sub PasteThing()
    Select Case tabMonsProp.SelectedItem.Tag
        Case bdTriggers
            If frmMDI.BufferType = bdEditTrigger Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdConversations
            If frmMDI.BufferType = bdEditConvo Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdItems
            If frmMDI.BufferType = bdEditItem Then
                frmMDI.EditPaste Me.Tag
            End If
    End Select
End Sub

Private Sub InitGame()
    Dim c As Integer, i As Integer
    ' Default size before load any picture
    Size = 1
    ' Default to normal picture style (not portrait)
    PictureStyle = 0
    ' Populate WAV name with Default
    cmbWAV.AddItem "[Default]"
    ' Set up Armor Type List
    For c = 0 To 7
        cmbArmor(c).Clear
        For i = 0 To 10
            cmbArmor(c).AddItem SetUpArmorType(i)
            cmbArmor(c).ItemData(cmbArmor(c).NewIndex) = i
        Next i
    Next c
    ' Set up Weakness Type
    For c = 0 To 7
        cmbResistance(c).Clear
        cmbResistance(c).AddItem "<None>"
        cmbResistance(c).AddItem "10%"
        cmbResistance(c).AddItem "20%"
        cmbResistance(c).AddItem "30%"
        cmbResistance(c).AddItem "40%"
        cmbResistance(c).AddItem "50%"
        cmbResistance(c).AddItem "60%"
        cmbResistance(c).AddItem "70%"
        cmbResistance(c).AddItem "80%"
        cmbResistance(c).AddItem "90%"
        cmbResistance(c).AddItem "Immune"
        cmbResistance(c).AddItem "Double Damage"
        cmbResistance(c).AddItem "Triple Damage"
    Next c
    ' Set up CombatRank
    cmbCombatRank.AddItem "Random"
    cmbCombatRank.AddItem "Back/Ranged"
    cmbCombatRank.AddItem "Middle"
    cmbCombatRank.AddItem "Front/Melee"
End Sub

Private Sub btnApply_Click()
    UpdateMons
    ShowMons TreeViewX, CreatureX
End Sub

Private Sub btnBrowse_Click()
    OpenPictureFile
    SetDirty True
End Sub

Private Sub btnBrowseLeft_Click()
    Select Case PictureStyle
        Case 0  ' Normal Picture
            NextPictureFile -1
        Case 1  ' Portrait Picture
            NextPortraitFile -1
    End Select
    SetDirty True
End Sub

Private Sub btnBrowseRight_Click()
    Select Case PictureStyle
        Case 0  ' Normal Picture
            NextPictureFile 1
        Case 1  ' Portrait Picture
            NextPortraitFile 1
    End Select
    SetDirty True
End Sub

Private Sub btnBrowseWAV_Click()
    OpenWAVFile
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
    UpdateMons
    Unload Me
End Sub

Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub btnPlayWAV_Click()
    PlaySound
End Sub

Private Sub btnPortrait_Click()
    PictureStyle = Abs(PictureStyle - 1)
    Select Case PictureStyle
        Case 0  ' Normal Picture
            ShowMonsPicture TmpPictureFile
            btnPortrait.Caption = "Portrait"
            shpFace.Visible = True
        Case 1  ' Portrait Picture
            ShowMonsPortrait TmpPortraitFile
            btnPortrait.Caption = "Miniature"
            shpFace.Visible = False
    End Select
End Sub

Private Sub chkAgressive_Click()
    SetDirty True
End Sub

Private Sub chkDMControlled_Click()
    SetDirty True
End Sub

Private Sub chkFamily_Click(Index As Integer)
    If Index = 0 Then
        txtLunacy.Enabled = chkFamily(0).Value > 0
        txtRevelry.Enabled = chkFamily(0).Value > 0
        txtWrath.Enabled = chkFamily(0).Value > 0
        txtPride.Enabled = chkFamily(0).Value > 0
        txtGreed.Enabled = chkFamily(0).Value > 0
        txtLust.Enabled = chkFamily(0).Value > 0
    End If
    SetDirty True
End Sub

Private Sub chkFriend_Click()
    SetDirty True
End Sub

Private Sub chkGuard_Click()
    SetDirty True
End Sub

Private Sub chkIsInanimate_Click()
    SetDirty True
End Sub

Private Sub chkIsMale_Click()
    SetDirty True
End Sub

Private Sub chkOnAdventure_Click()
    SetDirty True
End Sub

Private Sub chkRequiredInTome_Click()
    SetDirty True
End Sub

Private Sub chkSize_Click(Index As Integer)
    SetDirty True
End Sub

Private Sub cmbArmor_Click(Index As Integer)
    SetDirty True
End Sub

Private Sub cmbCombatRank_Click()
    SetDirty True
End Sub

Private Sub cmbResistance_Click(Index As Integer)
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub lstWAV_Click()
    ListSounds
End Sub

Private Sub picCreature_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    If PictureStyle = 0 Then
        MouseDown = True
        TmpFaceLeft = Int((shpFace.Left - CInt(picCreature.ScaleWidth - (picMons.Width * Size)) / 2) / Size)
        TmpFaceTop = Int((shpFace.Top - CInt(picCreature.ScaleHeight - (picMons.Height * Size)) / 2) / Size)
        fraMonsPic.Caption = "Face (" & TmpFaceLeft & "x" & TmpFaceTop & ")"
    End If
End Sub

Private Sub picCreature_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If MouseDown = True Then
        SetDirty True
        shpFace.Left = x: shpFace.Top = y
        TmpFaceLeft = Int((shpFace.Left - CInt(picCreature.ScaleWidth - (picMons.Width * Size)) / 2) / Size)
        TmpFaceTop = Int((shpFace.Top - CInt(picCreature.ScaleHeight - (picMons.Height * Size)) / 2) / Size)
        fraMonsPic.Caption = "Face (" & TmpFaceLeft & "x" & TmpFaceTop & ")"
    End If
End Sub

Private Sub picCreature_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    MouseDown = False
    fraMonsPic.Caption = "Picture (" & Format(picMons.Width) & "x" & Format(picMons.Height) & ")"
End Sub

Private Sub tabMonsProp_Click()
    Select Case tabMonsProp.SelectedItem.Tag
        Case bdGeneral
            fraMonsProp(0).ZOrder 0
        Case bdType
            fraMonsProp(1).ZOrder 0
        Case bdArmor
            fraMonsProp(2).ZOrder 0
        Case bdItems
            fraMonsProp(3).ZOrder 0
            ListItems
        Case bdTriggers
            fraMonsProp(3).ZOrder 0
            ListTriggers
        Case bdConversations
            fraMonsProp(3).ZOrder 0
            ListConvos
        Case bdSounds
            fraMonsProp(4).ZOrder 0
            ListSounds
        Case bdWeakness
            fraMonsProp(5).ZOrder 0
    End Select
End Sub

Public Sub ListSounds()
    Static LastChoice As Integer
    Dim c As Integer, i As Integer
    i = lstWAV.ListIndex
    ' Save previous selections
    If LastChoice > 0 Then
        LastChoice = LastChoice - 1
        If cmbWAV.Text = "[Default]" Then
            TmpWAV(LastChoice) = ""
        Else
            TmpWAV(LastChoice) = cmbWAV.Text
        End If
        TmpWAVFlag(LastChoice) = chkWAV.Value
        SetDirty True
    End If
    If i > -1 Then
        If TmpWAV(i) = "" Then
            cmbWAV.Text = "[Default]"
        Else
            cmbWAV.Text = TmpWAV(i)
        End If
        chkWAV.Value = TmpWAVFlag(i)
        LastChoice = i + 1
    End If
End Sub

Public Sub ListItems()
    Dim c As Integer
    If tabMonsProp.SelectedItem.Tag = bdItems Then
        lblAttached.Caption = "Items Attached to Creature"
        lstThings.Clear
        For c = 1 To CreatureX.Items.Count
            lstThings.AddItem CreatureX.Items(c).Name
            lstThings.ItemData(lstThings.NewIndex) = CreatureX.Items(c).Index
        Next c
    End If
End Sub

Public Sub ListTriggers()
    Dim c As Integer
    If tabMonsProp.SelectedItem.Tag = bdTriggers Then
        lblAttached.Caption = "Triggers Attached to Creature"
        lstThings.Clear
        For c = 1 To CreatureX.Triggers.Count
            lstThings.AddItem TriggerName(CreatureX.Triggers(c).TriggerType) & " " & CreatureX.Triggers(c).Name
            lstThings.ItemData(lstThings.NewIndex) = CreatureX.Triggers(c).Index
        Next c
    End If
End Sub

Public Sub ListConvos()
    Dim c As Integer
    If tabMonsProp.SelectedItem.Tag = bdConversations Then
        lblAttached.Caption = "Conversations Attached to Creature"
        lstThings.Clear
        For c = 1 To CreatureX.Conversations.Count
            If CreatureX.CurrentConvo = CreatureX.Conversations(c).Index Then
                lstThings.AddItem "<Default> " & CreatureX.Conversations(c).Name
            Else
                lstThings.AddItem CreatureX.Conversations(c).Name
            End If
            lstThings.ItemData(lstThings.NewIndex) = CreatureX.Conversations(c).Index
        Next c
    End If
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Public Sub ShowMons(InTree As TreeView, InMons As Creature)
    Dim c As Integer, i As Integer
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set CreatureX = InMons
    Me.Caption = "Creature [" & CreatureX.Name & "]"
    txtName.Text = CreatureX.Name
    txtComments.Text = CreatureX.Comments
    txtRace.Text = CreatureX.Race
    ' Load and paint Picture from myPicture
    PictureDir = App.Path & "\data\graphics\creatures"
    TmpPictureFile = CreatureX.PictureFile
    TmpFaceLeft = CreatureX.FaceLeft
    TmpFaceTop = CreatureX.FaceTop
    TmpPortraitFile = CreatureX.PortraitFile
    Select Case PictureStyle
        Case 0  ' Normal Picture
            If Len(TmpPictureFile) > 0 Then
                ShowMonsPicture TmpPictureFile
            End If
        Case 1  ' Portrait Picture
            If Len(TmpPortraitFile) > 0 Then
                ShowMonsPortrait TmpPortraitFile
            End If
    End Select
    chkIsInanimate.Value = CreatureX.IsInanimate * CInt(True)
    chkFriend.Value = CreatureX.Friendly * CInt(True)
    chkDMControlled.Value = CreatureX.DMControlled * CInt(True)
    chkAgressive.Value = CreatureX.Agressive * CInt(True)
    chkGuard.Value = CreatureX.Guard * CInt(True)
    chkIsMale.Value = CreatureX.Male * CInt(True)
    chkOnAdventure.Value = CreatureX.OnAdventure * CInt(True)
    chkRequiredInTome.Value = CreatureX.RequiredInTome * CInt(True)
    txtStrength.Text = Val(CreatureX.Strength)
    txtAgility.Text = Val(CreatureX.Agility)
    txtWill.Text = Val(CreatureX.Will)
    txtSkillPoints.Text = Val(CreatureX.SkillPoints)
    txtExperiencePoints.Text = Val(CreatureX.ExperiencePoints)
    txtLevel.Text = Val(CreatureX.Level)
    txtEternium.Text = Val(CreatureX.Eternium)
    txtMovement.Text = Val(CreatureX.MovementCost)
    txtActionPts.Text = Val(CreatureX.ActionPointsMax)
    ' Vices
    txtLunacy.Text = Val(CreatureX.Lunacy)
    txtRevelry.Text = Val(CreatureX.Revelry)
    txtWrath.Text = Val(CreatureX.Wrath)
    txtPride.Text = Val(CreatureX.Pride)
    txtGreed.Text = Val(CreatureX.Greed)
    txtLust.Text = Val(CreatureX.Lust)
    ' Family
    For c = 0 To 9
        chkFamily(c).Value = CreatureX.Family(c) * CInt(True)
    Next c
    txtLunacy.Enabled = chkFamily(0).Value > 0
    txtRevelry.Enabled = chkFamily(0).Value > 0
    txtWrath.Enabled = chkFamily(0).Value > 0
    txtPride.Enabled = chkFamily(0).Value > 0
    txtGreed.Enabled = chkFamily(0).Value > 0
    txtLust.Enabled = chkFamily(0).Value > 0
    ' CombatRank
    cmbCombatRank.ListIndex = CreatureX.CombatRank
    ' Size
    For c = 0 To 4
        chkSize(c).Value = CreatureX.Size(c) * CInt(True)
    Next c
    txtHPNow.Text = Val(CreatureX.HPNow)
    txtHPMax.Text = Val(CreatureX.HPMax)
    ' Show Body Type and Resistance
    For c = 0 To 7
        txtAR(c) = CreatureX.Resistance(c)
        cmbArmor(c).ListIndex = 0
        For i = 0 To cmbArmor(0).ListCount - 1
            If CreatureX.BodyType(c) = cmbArmor(c).ItemData(i) Then
                cmbArmor(c).ListIndex = i
                Exit For
            End If
        Next i
    Next c
    ' Resistance Type Bonus
    For c = 0 To 7
        cmbResistance(c).ListIndex = CreatureX.ResistanceTypeBonus(c)
    Next c
    ' Populate tmp Sound information
    For c = 0 To 3
        Select Case c
            Case 0
                TmpWAV(c) = CreatureX.MoveWAV
                TmpWAVFlag(c) = CreatureX.MoveWAVOneTime * CInt(True)
            Case 1
                TmpWAV(c) = CreatureX.AttackWAV
                TmpWAVFlag(c) = CreatureX.AttackWAVOneTime * CInt(True)
            Case 2
                TmpWAV(c) = CreatureX.HitWAV
                TmpWAVFlag(c) = CreatureX.HitWAVOneTime * CInt(True)
            Case 3
                TmpWAV(c) = CreatureX.DieWAV
                TmpWAVFlag(c) = CreatureX.DieWAVOneTime * CInt(True)
        End Select
    Next c
    lstWAV.ListIndex = 0
    ListSounds
    ' List other stuff
    ListItems
    ListTriggers
    ListConvos
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Sub ShowMonsPortrait(FileName As String)
    Dim x As Integer, y As Integer
    Dim NewWidth As Integer, NewHeight As Integer
    Dim bmMons As BITMAPINFO, hMemMons As Long
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, rc As Long, TransparentRGB As Long
    Dim PortraitFile As String
    Screen.MousePointer = 11    ' Hourglass
    ' Load Bitmap
    PortraitFile = Dir(frmMDI.Tome.LoadPath & "\" & FileName)
    If PortraitFile = "" Then
        PortraitFile = App.Path & "\data\graphics\portraits\" & FileName
    Else
        PortraitFile = frmMDI.Tome.LoadPath & "\" & FileName
    End If
    PortraitDir = ClipPath(PortraitFile)
    frmMDI.ShowMsg "Loading Portrait " & FileName & "..."
    ' Load Creature bitmap
    ReadBitmapFile PortraitFile, bmMons, hMemMons, TransparentRGB
    ' Make a copy of the current palette for the Portrait
    bmBlack = bmMons
    ' Then change Pure Blue to Pure Black
    ChangeColor bmBlack, TransparentRGB, 0, 0, 0
    ' Paint bitmap to Portrait box using converted palette
    lpMem = GlobalLock(hMemMons)
    picMons.Width = bmMons.bmiHeader.biWidth
    picMons.Height = bmMons.bmiHeader.biHeight
    rc = StretchDIBits(picMons.hdc, _
        0, 0, bmMons.bmiHeader.biWidth, bmMons.bmiHeader.biHeight, _
        0, 0, bmMons.bmiHeader.biWidth, bmMons.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    picMons.Refresh
    ' Convert to Mask and copy to picMask (pure Blue is the mask color)
    MakeMask bmMons, bmMask, TransparentRGB
    picMask.Width = bmMons.bmiHeader.biWidth
    picMask.Height = bmMons.bmiHeader.biHeight
    rc = StretchDIBits(picMask.hdc, _
        0, 0, bmMons.bmiHeader.biWidth, bmMons.bmiHeader.biHeight, _
        0, 0, bmMons.bmiHeader.biWidth, bmMons.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    picMask.Refresh
    ' Release memory
    rc = GlobalUnlock(hMemMons)
    rc = GlobalFree(hMemMons)
    ' Resize Creature to fit in space available
    Size = 1
    If picMons.Width > 66 Then
        Size = 66 / picMons.Width
    End If
    If picMons.Height * Size > 76 Then
        Size = 76 / picMons.Height
    End If
    ' Center Creature in frame
    x = CInt(picCreature.ScaleWidth - (picMons.Width * Size)) / 2
    y = CInt(picCreature.ScaleHeight - (picMons.Height * Size)) / 2
    NewHeight = CInt(picMons.Height * Size)
    NewWidth = CInt(picMons.Width * Size)
    ' Paint Creature
    picCreature.Cls
    rc = SetStretchBltMode(picCreature.hdc, 3)
    rc = StretchBlt(picCreature.hdc, x, y, NewWidth, NewHeight, _
        picMask.hdc, 0, 0, picMask.Width, picMask.Height, SRCAND)
    rc = StretchBlt(picCreature.hdc, x, y, NewWidth, NewHeight, _
        picMons.hdc, 0, 0, picMons.Width, picMons.Height, SRCPAINT)
    picCreature.Refresh
    Screen.MousePointer = 0     ' Default
End Sub

Private Sub ShowMonsPicture(FileName As String)
    Dim x As Integer, y As Integer
    Dim NewWidth As Integer, NewHeight As Integer
    Dim bmMons As BITMAPINFO, hMemMons As Long
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, rc As Long, TransparentRGB As Long
    Dim PictureFile As String
    Screen.MousePointer = 11    ' Hourglass
    ' Load Bitmap
    PictureFile = Dir(frmMDI.Tome.LoadPath & "\" & FileName)
    If PictureFile = "" Then
        PictureFile = App.Path & "\data\graphics\creatures\" & FileName
    Else
        PictureFile = frmMDI.Tome.LoadPath & "\" & FileName
    End If
    PictureDir = ClipPath(PictureFile)
    frmMDI.ShowMsg "Loading Picture " & FileName & "..."
    ' Load Creature bitmap
    ReadBitmapFile PictureFile, bmMons, hMemMons, TransparentRGB
    ' Make a copy of the current palette for the picture
    bmBlack = bmMons
    ' Then change Pure Blue to Pure Black
    ChangeColor bmBlack, TransparentRGB, 0, 0, 0
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemMons)
    picMons.Width = bmMons.bmiHeader.biWidth
    picMons.Height = bmMons.bmiHeader.biHeight
    rc = StretchDIBits(picMons.hdc, _
        0, 0, bmMons.bmiHeader.biWidth, bmMons.bmiHeader.biHeight, _
        0, 0, bmMons.bmiHeader.biWidth, bmMons.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    picMons.Refresh
    ' Convert to Mask and copy to picMask (pure Blue is the mask color)
    MakeMask bmMons, bmMask, TransparentRGB
    picMask.Width = bmMons.bmiHeader.biWidth
    picMask.Height = bmMons.bmiHeader.biHeight
    rc = StretchDIBits(picMask.hdc, _
        0, 0, bmMons.bmiHeader.biWidth, bmMons.bmiHeader.biHeight, _
        0, 0, bmMons.bmiHeader.biWidth, bmMons.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    picMask.Refresh
    ' Release memory
    rc = GlobalUnlock(hMemMons)
    rc = GlobalFree(hMemMons)
    ' Resize Creature to fit in space available
    Size = 1
    If picMons.Width > picCreature.ScaleWidth Then
        Size = picCreature.ScaleWidth / picMons.Width
    End If
    If picMons.Height * Size > picCreature.ScaleHeight Then
        Size = picCreature.ScaleHeight / picMons.Height
    End If
    ' Center Creature in frame
    x = CInt(picCreature.ScaleWidth - (picMons.Width * Size)) / 2
    y = CInt(picCreature.ScaleHeight - (picMons.Height * Size)) / 2
    NewHeight = CInt(picMons.Height * Size)
    NewWidth = CInt(picMons.Width * Size)
    ' Paint Creature
    picCreature.Cls
    rc = SetStretchBltMode(picCreature.hdc, 3)
    rc = StretchBlt(picCreature.hdc, x, y, NewWidth, NewHeight, _
        picMask.hdc, 0, 0, picMask.Width, picMask.Height, SRCAND)
    rc = StretchBlt(picCreature.hdc, x, y, NewWidth, NewHeight, _
        picMons.hdc, 0, 0, picMons.Width, picMons.Height, SRCPAINT)
    fraMonsPic.Caption = "Picture (" & Format(picMons.Width) & "x" & Format(picMons.Height) & ")"
    picCreature.Refresh
    ' Size shpFace Normal: Width=66, Height=76
    shpFace.Width = 33 * Size: shpFace.Height = 38 * Size
    shpFace.Left = x + TmpFaceLeft * Size
    shpFace.Top = y + TmpFaceTop * Size
    Screen.MousePointer = 0     ' Default
End Sub

Private Sub OpenPictureFile()
    On Error Resume Next
    Select Case PictureStyle
        Case 0  ' Normal Picture
            dlgFile.FileName = App.Path & "\Data\Graphics\Creatures\*.bmp"
        Case 1  ' Portrait Picture
            dlgFile.FileName = App.Path & "\Data\Graphics\Portraits\*.bmp"
    End Select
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
    Select Case PictureStyle
        Case 0  ' Normal Picture
            TmpPictureFile = dlgFile.FileTitle
            ShowMonsPicture TmpPictureFile
        Case 1  ' Portrait Picture
            TmpPortraitFile = dlgFile.FileTitle
            ShowMonsPortrait TmpPortraitFile
    End Select
    SetDirty True
End Sub

Private Sub NextPortraitFile(Direction As Integer)
    ' -1 is Left, 1 is Right
    Dim FileName As String, LastFile As String
    ' Count the PortraitFiles
    FileName = Dir(PortraitDir & "\*.bmp")
    Do Until FileName = ""
        If Direction = -1 Then  ' Left
            If LastFile = "" Then
                LastFile = "1"
            End If
            If FileName < TmpPortraitFile And FileName > LastFile Then
                LastFile = FileName
            End If
        Else    ' Right
            If LastFile = "" Then
                LastFile = "~"
            End If
            If FileName > TmpPortraitFile And FileName < LastFile Then
                LastFile = FileName
            End If
        End If
        FileName = Dir
    Loop
    If LastFile <> "1" And LastFile <> "~" Then
        TmpPortraitFile = LastFile
        ShowMonsPortrait TmpPortraitFile
    ElseIf LastFile = "1" Then
        TmpPortraitFile = ""
        ShowMonsPortrait TmpPortraitFile
    End If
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
        ShowMonsPicture TmpPictureFile
    End If
End Sub

Private Sub OpenWAVFile()
    On Error Resume Next
    ChDir App.Path & "\data\sounds"
    dlgFile.CancelError = True
    dlgFile.Filter = "Sounds (*.wav)|*.wav|All Files (*.*)|*.*"
    dlgFile.FilterIndex = 1
    dlgFile.Flags = &H2000&
    dlgFile.ShowOpen
    If Err.Number = cdlCancel Then
        Exit Sub
    End If
    ' Depending on file chosen, get other files
    cmbWAV.Text = dlgFile.FileTitle
    SetDirty True
End Sub

Private Sub PlaySound()
    Screen.MousePointer = 11
    If cmbWAV.Text = "[Default]" Or cmbWAV.Text = "" Then
        Select Case lstWAV.ListIndex
            Case 0  ' Move
                modDM.PlaySound "step1.wav", True
            Case 1  ' Attack
            Case 2  ' Hit
                modDM.PlaySound "hit.wav", True
            Case 3  ' Die
                modDM.PlaySound "monsdie.wav", True
        End Select
    Else
        modDM.PlaySound cmbWAV.Text, True
    End If
    Screen.MousePointer = 0
End Sub

Private Sub UpdateMons()
    Dim c As Integer, i As Integer
    CreatureX.Name = txtName.Text
    CreatureX.Comments = txtComments.Text
    CreatureX.Race = txtRace.Text
    ' Load and paint Picture from myPicture
    CreatureX.PictureFile = TmpPictureFile
    CreatureX.PortraitFile = TmpPortraitFile
    CreatureX.FaceLeft = (shpFace.Left - CInt(picCreature.ScaleWidth - (picMons.Width * Size)) / 2) / Size
    CreatureX.FaceTop = (shpFace.Top - CInt(picCreature.ScaleHeight - (picMons.Height * Size)) / 2) / Size
    CreatureX.IsInanimate = chkIsInanimate.Value * CInt(True)
    CreatureX.Friendly = chkFriend.Value * CInt(True)
    CreatureX.DMControlled = chkDMControlled.Value * CInt(True)
    CreatureX.Guard = chkGuard.Value * CInt(True)
    CreatureX.Agressive = chkAgressive.Value * CInt(True)
    CreatureX.Male = chkIsMale.Value * CInt(True)
    CreatureX.OnAdventure = chkOnAdventure.Value * CInt(True)
    CreatureX.RequiredInTome = chkRequiredInTome.Value * CInt(True)
    CreatureX.Strength = CInt(txtStrength.Text)
    CreatureX.Agility = CInt(txtAgility.Text)
    CreatureX.Will = CInt(txtWill.Text)
    CreatureX.ExperiencePoints = CLng(txtExperiencePoints.Text)
    CreatureX.SkillPoints = CInt(txtSkillPoints.Text)
    CreatureX.Level = CInt(txtLevel.Text)
    CreatureX.Eternium = CInt(txtEternium.Text)
    ' Vices
    CreatureX.Lunacy = CInt(txtLunacy.Text)
    CreatureX.Revelry = CInt(txtRevelry.Text)
    CreatureX.Wrath = CInt(txtWrath.Text)
    CreatureX.Pride = CInt(txtPride.Text)
    CreatureX.Greed = CInt(txtGreed.Text)
    CreatureX.Lust = CInt(txtLust.Text)
    ' Family
    For c = 0 To 9
        CreatureX.Family(c) = chkFamily(c).Value * CInt(True)
    Next c
    ' Size
    For c = 0 To 4
        CreatureX.Size(c) = chkSize(c).Value * CInt(True)
    Next c
    CreatureX.HPMax = CInt(txtHPMax.Text)
    CreatureX.HPNow = CInt(txtHPNow.Text)
    ' Populate tmp armor information
    For c = 0 To 7
        CreatureX.Resistance(c) = Val(txtAR(c))
        CreatureX.BodyType(c) = cmbArmor(c).ItemData(cmbArmor(c).ListIndex)
    Next c
    ' Populate Resistance Bonus
    For c = 0 To 7
        CreatureX.ResistanceTypeBonus(c) = cmbResistance(c).ListIndex
    Next c
    ' Populate tmp sound information
    For c = 0 To 3
        Select Case c
            Case 0
                CreatureX.MoveWAV = TmpWAV(c)
                CreatureX.MoveWAVOneTime = TmpWAVFlag(c) * CInt(True)
            Case 1
                CreatureX.AttackWAV = TmpWAV(c)
                CreatureX.AttackWAVOneTime = TmpWAVFlag(c) * CInt(True)
            Case 2
                CreatureX.HitWAV = TmpWAV(c)
                CreatureX.HitWAVOneTime = TmpWAVFlag(c) * CInt(True)
            Case 3
                CreatureX.DieWAV = TmpWAV(c)
                CreatureX.DieWAVOneTime = TmpWAVFlag(c) * CInt(True)
        End Select
    Next c
    ' Update ProjectList
    TreeViewX.Nodes(Me.Tag).Text = CreatureX.Name
    SetDirty False
End Sub

Private Sub txtAgility_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtAgility_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtAR_Change(Index As Integer)
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtAR_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtComments_Change()
    SetDirty True
End Sub

Private Sub txtEternium_Change()
    Limit Me.ActiveControl, 0, bdByte
    If Val(txtEternium.Text) > CreatureX.EterniumMax Then
        txtEternium.Text = CreatureX.EterniumMax
    End If
    SetDirty True
End Sub

Private Sub txtEternium_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtExperiencePoints_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdLong)
End Sub


Private Sub txtGreed_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtGreed_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtHPMax_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtHPNow_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtLevel_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtHPMax_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtHPNow_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtLevel_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtLunacy_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtLunacy_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtLust_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtLust_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub

Private Sub txtPride_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtPride_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtRace_Change()
    SetDirty True
End Sub

Private Sub txtRevelry_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtRevelry_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtSkillPoints_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtExperiencePoints_Change()
    Limit Me.ActiveControl, 0, bdLong
    SetDirty True
End Sub

Private Sub txtSkillPoints_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtStrength_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtStrength_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtWill_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtWill_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtWrath_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtWrath_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub
