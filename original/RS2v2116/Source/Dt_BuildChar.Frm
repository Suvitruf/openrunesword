VERSION 5.00
Begin VB.Form frmBuildPC 
   BackColor       =   &H00404040&
   BorderStyle     =   3  'Fixed Dialog
   ClientHeight    =   3930
   ClientLeft      =   3240
   ClientTop       =   5715
   ClientWidth     =   7200
   ControlBox      =   0   'False
   LinkTopic       =   "Form2"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   Picture         =   "Dt_BuildChar.frx":0000
   ScaleHeight     =   262
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   480
   ShowInTaskbar   =   0   'False
   Begin VB.PictureBox picSupplies 
      Appearance      =   0  'Flat
      AutoSize        =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   270
      Left            =   4230
      Picture         =   "Dt_BuildChar.frx":1F3E2
      ScaleHeight     =   270
      ScaleWidth      =   2790
      TabIndex        =   46
      Top             =   3135
      Width           =   2790
      Begin VB.Label lblObjects 
         Alignment       =   2  'Center
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         BackStyle       =   0  'Transparent
         Caption         =   "Supplies"
         BeginProperty Font 
            Name            =   "Times New Roman"
            Size            =   12
            Charset         =   0
            Weight          =   700
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         ForeColor       =   &H00C0C0C0&
         Height          =   270
         Index           =   1
         Left            =   0
         TabIndex        =   47
         Top             =   -30
         Width           =   2790
      End
      Begin VB.Label lblObjectsBack 
         Alignment       =   2  'Center
         Appearance      =   0  'Flat
         BackColor       =   &H00000000&
         BackStyle       =   0  'Transparent
         Caption         =   "Supplies"
         BeginProperty Font 
            Name            =   "Times New Roman"
            Size            =   12
            Charset         =   0
            Weight          =   700
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         ForeColor       =   &H00000000&
         Height          =   270
         Index           =   1
         Left            =   -30
         TabIndex        =   48
         Top             =   0
         Width           =   2790
      End
   End
   Begin VB.PictureBox picEquipped 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   270
      Left            =   1335
      Picture         =   "Dt_BuildChar.frx":2055C
      ScaleHeight     =   270
      ScaleWidth      =   2790
      TabIndex        =   43
      Top             =   3150
      Width           =   2790
      Begin VB.Label lblObjects 
         Alignment       =   2  'Center
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         BackStyle       =   0  'Transparent
         Caption         =   "Equipped"
         BeginProperty Font 
            Name            =   "Times New Roman"
            Size            =   12
            Charset         =   0
            Weight          =   700
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         ForeColor       =   &H00C0C0C0&
         Height          =   270
         Index           =   0
         Left            =   0
         TabIndex        =   44
         Top             =   -30
         Width           =   2790
      End
      Begin VB.Label lblObjectsBack 
         Alignment       =   2  'Center
         Appearance      =   0  'Flat
         BackColor       =   &H00000000&
         BackStyle       =   0  'Transparent
         Caption         =   "Equipped"
         BeginProperty Font 
            Name            =   "Times New Roman"
            Size            =   12
            Charset         =   0
            Weight          =   700
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         ForeColor       =   &H00000000&
         Height          =   270
         Index           =   0
         Left            =   -30
         TabIndex        =   45
         Top             =   0
         Width           =   2790
      End
   End
   Begin VB.ListBox lstRace 
      BackColor       =   &H00808080&
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   11.25
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H0000FFFF&
      Height          =   2610
      Left            =   1320
      MultiSelect     =   1  'Simple
      TabIndex        =   42
      Top             =   480
      Visible         =   0   'False
      Width           =   2790
   End
   Begin VB.TextBox txtName 
      Alignment       =   2  'Center
      BackColor       =   &H00808080&
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   11.25
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H0000FFFF&
      Height          =   330
      Left            =   1320
      TabIndex        =   41
      Text            =   "Sir Bounty"
      Top             =   105
      Visible         =   0   'False
      Width           =   2790
   End
   Begin VB.PictureBox picChar 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00808080&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   1140
      Left            =   195
      ScaleHeight     =   76
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   66
      TabIndex        =   0
      Top             =   195
      Width           =   990
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "New"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   240
      Index           =   3
      Left            =   2940
      TabIndex        =   39
      Top             =   3465
      Width           =   1290
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Ok"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   240
      Index           =   2
      Left            =   5715
      TabIndex        =   37
      Top             =   3465
      Width           =   1290
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Save"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   240
      Index           =   1
      Left            =   4365
      TabIndex        =   35
      Top             =   3465
      Width           =   1290
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Roster..."
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   240
      Index           =   0
      Left            =   195
      TabIndex        =   33
      Top             =   3465
      Width           =   1290
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Skills/Limitations"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   11
      Left            =   1320
      TabIndex        =   32
      Top             =   1455
      Width           =   2790
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Character"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   21
      Left            =   5685
      TabIndex        =   31
      Top             =   1455
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Saving Rolls"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   31
      Left            =   4200
      TabIndex        =   30
      Top             =   1455
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Limitation #3"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   30
      Left            =   2775
      TabIndex        =   29
      Top             =   2775
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Limitation #2"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   29
      Left            =   2775
      TabIndex        =   28
      Top             =   2445
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Limitation #1"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   28
      Left            =   2775
      TabIndex        =   27
      Top             =   2115
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Skill #5"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   27
      Left            =   2760
      TabIndex        =   26
      Top             =   1785
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Skill #4"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   26
      Left            =   1335
      TabIndex        =   25
      Top             =   2775
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Skill #3"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   25
      Left            =   1335
      TabIndex        =   24
      Top             =   2445
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Skill #2"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   24
      Left            =   1335
      TabIndex        =   23
      Top             =   2115
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Skill #1"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   23
      Left            =   1335
      TabIndex        =   22
      Top             =   1785
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Chaos 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   22
      Left            =   5685
      TabIndex        =   21
      Top             =   2775
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Pride 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   20
      Left            =   5670
      TabIndex        =   20
      Top             =   2445
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Fear 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   19
      Left            =   5670
      TabIndex        =   19
      Top             =   2115
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Greed 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   18
      Left            =   5670
      TabIndex        =   18
      Top             =   1785
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Poison 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   17
      Left            =   4215
      TabIndex        =   17
      Top             =   1785
      Width           =   1365
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Magic 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   16
      Left            =   4215
      TabIndex        =   16
      Top             =   2445
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Death 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   15
      Left            =   4215
      TabIndex        =   15
      Top             =   2775
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Stone 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   14
      Left            =   4230
      TabIndex        =   14
      Top             =   2115
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Base 3200"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   13
      Left            =   2775
      TabIndex        =   13
      Top             =   1125
      Width           =   1350
   End
   Begin VB.Label lblPC 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Sir Bounty"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   0
      Left            =   1335
      TabIndex        =   12
      Top             =   135
      Width           =   2790
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "HP 999/999"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   0
      Left            =   4230
      TabIndex        =   11
      Top             =   135
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Muscle 99"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   3
      Left            =   5685
      TabIndex        =   10
      Top             =   135
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "END 99/99"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   1
      Left            =   4215
      TabIndex        =   9
      Top             =   465
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "AR 10"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   2
      Left            =   4215
      TabIndex        =   8
      Top             =   795
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Speed 99"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   4
      Left            =   5685
      TabIndex        =   7
      Top             =   465
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Will 99"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   5
      Left            =   5670
      TabIndex        =   6
      Top             =   795
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Fame 23"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   6
      Left            =   1320
      TabIndex        =   5
      Top             =   1125
      Width           =   1350
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Skill 3200000"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   7
      Left            =   1320
      TabIndex        =   4
      Top             =   795
      Width           =   2790
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Lawful"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   8
      Left            =   4200
      TabIndex        =   3
      Top             =   1125
      Width           =   1350
   End
   Begin VB.Label lblPC 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Myth Walker/Dreamer"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   1
      Left            =   1335
      TabIndex        =   2
      Top             =   465
      Width           =   2790
   End
   Begin VB.Label lblStat 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Poison 20%"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   270
      Index           =   9
      Left            =   5685
      TabIndex        =   1
      Top             =   1125
      Width           =   1350
   End
   Begin VB.Shape shpStat 
      BorderStyle     =   0  'Transparent
      FillColor       =   &H00404040&
      FillStyle       =   0  'Solid
      Height          =   180
      Index           =   2
      Left            =   4260
      Top             =   855
      Width           =   1035
   End
   Begin VB.Shape shpStat 
      BorderStyle     =   0  'Transparent
      FillColor       =   &H00C00000&
      FillStyle       =   0  'Solid
      Height          =   180
      Index           =   5
      Left            =   5715
      Top             =   855
      Width           =   1035
   End
   Begin VB.Shape shpStat 
      BorderStyle     =   0  'Transparent
      FillColor       =   &H00C00000&
      FillStyle       =   0  'Solid
      Height          =   180
      Index           =   4
      Left            =   5715
      Top             =   525
      Width           =   1035
   End
   Begin VB.Shape shpStat 
      BorderStyle     =   0  'Transparent
      FillColor       =   &H00C00000&
      FillStyle       =   0  'Solid
      Height          =   180
      Index           =   3
      Left            =   5715
      Top             =   195
      Width           =   1020
   End
   Begin VB.Shape shpStat 
      BorderStyle     =   0  'Transparent
      FillColor       =   &H000000C0&
      FillStyle       =   0  'Solid
      Height          =   180
      Index           =   1
      Left            =   4260
      Top             =   525
      Width           =   1035
   End
   Begin VB.Shape shpStat 
      BorderStyle     =   0  'Transparent
      FillColor       =   &H000000C0&
      FillStyle       =   0  'Solid
      Height          =   180
      Index           =   0
      Left            =   4260
      Top             =   195
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Roster..."
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   240
      Index           =   0
      Left            =   165
      TabIndex        =   34
      Top             =   3480
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Save"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   240
      Index           =   1
      Left            =   4335
      TabIndex        =   36
      Top             =   3495
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Ok"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   240
      Index           =   2
      Left            =   5685
      TabIndex        =   38
      Top             =   3480
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "New"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   240
      Index           =   3
      Left            =   2910
      TabIndex        =   40
      Top             =   3495
      Width           =   1290
   End
End
Attribute VB_Name = "frmBuildPC"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim LastChoice As Integer
Dim PlayerName As String
Dim Q As String
Dim Race(12) As String
Dim GuildName(20) As String
Dim Skills(25) As String
Public AskSeq As Integer
Dim Answer(3) As String
Dim Reply As Integer

Private Sub DoAction(InAction As Integer)
    Select Case InAction
        Case 0  ' Roster
        Case 1  ' Save
            ' Save Character
        Case 2  ' Cancel
            Unload frmBuildPC
            frmGM.Show
        Case 3  ' New
    End Select
End Sub
Private Sub MakeCharRace(ModRace As Integer, RaceCost As Integer)
    Dim Algn As Integer, Power As Integer, Speed As Integer, Mental As Integer
    Dim Super As Integer, Fear As Integer, Pride As Integer, Chaos As Integer, Greed As Integer
    Dim SaveVsDeath As Integer, SaveVsMagic As Integer, SaveVsStone As Integer, SaveVsDragon As Integer
    ' Check if race adding not different, quit.
    If Player.i(0) = (Player.i(0) Or Bit(ModRace)) Then
        Exit Sub
    End If
    Player.i(0) = Player.i(0) Or Bit(ModRace)
    ' Modifies stats based on ModRace as below
    Algn = 0: Power = 0: Speed = 0: Mental = 0
    Super = 0: Fear = 0: Pride = 0: Chaos = 0: Greed = 0
    SaveVsDeath = 0: SaveVsMagic = 0: SaveVsStone = 0: SaveVsDragon = 0
    Select Case ModRace
        Case 0 ' Islanders
            Algn = 55: Power = 6: Speed = -2: Mental = -3
            Fear = 3
        Case 1  ' Xal
            Algn = 80: Power = 2: Speed = 3: Mental = -3
            Chaos = 2: Greed = 2: Pride = 2
        Case 2  ' Gauls
            Algn = 90: Power = -1: Speed = 4: Mental = -1
            Chaos = 3
        Case 3  ' Faigan
            Algn = 70: Power = -1: Speed = -1: Mental = 4
        Case 4  ' Skandars
            Algn = 30: Power = 0: Speed = 4: Mental = -2
            Super = 5: Chaos = 3
        Case 5  ' Zurish
            Algn = 25: Power = 2: Speed = -1: Mental = 1
            Super = 3
        Case 6  ' Northmen
            Algn = 15: Power = 0: Speed = 2: Mental = 0
        Case 7  ' Drek
            Algn = 120: Power = 3: Speed = -2: Mental = 0
            Pride = 5
        Case 8  ' Jafra
            Algn = 65: Power = -4: Speed = 2: Mental = 3
            Greed = 5
            ' Add 100 BP
            Player.i(34) = Player.i(34) + 100
        Case 9  ' Andorians
            Algn = 30: Power = 0: Speed = 0: Mental = 1
            Greed = 3
        Case 10  ' Landothians
            Algn = 60: Power = -1: Speed = 2: Mental = 1
            Super = 2
        Case 11 ' Myth Walkers
            Algn = 5: Power = 1: Speed = 1: Mental = 0
        Case 12 ' Outlander
            Algn = Int(Rnd * 50) + 25: Power = Int(Rnd * 5) - 2: Speed = Int(Rnd * 5) - 2: Mental = Int(Rnd * 5) - 2
    End Select
    ' Set stats
    Player.i(33) = Int((Player.i(33) + Algn) / 2)
    Player.i(9) = Player.i(9) + Power
    Player.i(12) = Player.i(12) + Speed
    Player.i(15) = Player.i(15) + Mental
    Player.i(21) = Player.i(21) + Greed
    Player.i(22) = Player.i(22) + Super
    Player.i(23) = Player.i(23) + Pride
    Player.i(24) = Player.i(24) + Chaos
    Player.i(25) = Player.i(25) + Fear
    ' Add cost to skill point base
    Player.i(43) = Player.i(43) + RaceCost
End Sub
Private Sub MakeCharNew()
    Dim c As Integer, i As Integer, NewPlayer As Character
    ' First, wipe out what was there
    Player = NewPlayer
    ' Set default HitPoints
    Player.i(2) = 10
    ' Set HP Now and Max equal to HP Base
    Player.i(3) = Player.i(2)
    Player.i(4) = Player.i(2)
    ' Set default GeoNow to -1 (in Inn)
    Player.i(6) = -1
    ' Set default stats
    Player.i(9) = 10    ' Muscle
    Player.i(12) = 10   ' Speed
    Player.i(15) = 10   ' Will
    Player.i(34) = 0    ' BP
    Player.i(43) = 0    ' Skill Point Base
    Player.i(7) = 10    ' Save vs. Death
    Player.i(8) = 12    ' Save vs. Magic
    Player.i(19) = 14   ' Save vs. Stone
    Player.i(20) = 16   ' Save vs. Dragon
    Player.i(21) = 10   ' Greed
    Player.i(22) = 10   ' Superstition
    Player.i(23) = 10   ' Pride
    Player.i(24) = 10   ' Chaos
    Player.i(25) = 10   ' Fear
    ' Endurance is Muscle plus Will
    Player.i(18) = Player.i(9) + Player.i(15)
End Sub
Private Function MakeCharName() As String
    ' Function to make random name for character
    Dim Letters As Variant
    Dim Vowel As Variant
    Dim Name As String
    Dim c As Integer, i As Integer
    Randomize
    Letters = Array("ch", "th", "cr", "l", "br", "d", "f", "g", "j", "k", "m", "n", "p", "r", "s", "t", "v", "w", "z", "tr", "st", "sh")
    Vowel = Array("a", "e", "i", "o", "u", "y")
    Name = UCase(Mid(Letters(Int(Rnd * 21)), 1, 1)) & Vowel(Int(Rnd * 6)) & Letters(Int(Rnd * 21))
    If Int(Rnd * 100) > 80 Then
        Name = Name & Vowel(Int(Rnd * 6)) & Letters(Int(Rnd * 21))
    End If
    Name = Name & " " & UCase(Mid(Letters(Int(Rnd * 21)), 1, 1)) & Vowel(Int(Rnd * 6)) & Letters(Int(Rnd * 21))
    If Int(Rnd * 100) > 80 Then
        Name = Name & Vowel(Int(Rnd * 6)) & Letters(Int(Rnd * 21))
    End If
    MakeCharName = Name
End Function
Private Sub MakeCharSkills()
    Dim c As Integer
    ' Que up skills list for race
    For c = 0 To 14
        If (Player.i(0) And Bit(c)) > 0 Then
            Select Case c
                Case 0  ' Islander
                    AddSkill 21, 0  ' Armor Lore
                    AddSkill 15, 0  ' Rage
                Case 1  ' Xal
                    AddSkill 13, 0  ' Backstab
                Case 2  ' Gaul
                    AddSkill 5, 0   ' Thieving
                    AddSkill 14, 0  ' Picklocks
                Case 3  ' Faigan
                    AddSkill 1, 0   ' Sorcery
                    ' Magic
                    Player.i(35) = Player.i(35) Or Bit(8)
                Case 4  ' Skandar
                    AddSkill 11, 0  ' Leap
                    AddSkill 2, 0   ' Targeting
                Case 5  ' Zurish
                Case 6  ' Northmen
                    AddSkill 19, 0  ' Animal Lore
                Case 7  ' Drek
                    AddSkill 16, 0  ' Surprise
                Case 8  ' Jafra
                    AddSkill 22, 0  ' Leadership
                Case 9  ' Andorian
                    AddSkill 3, 0   ' Haggling
                    AddSkill 4, 0   ' Jewler
                Case 10 ' Landothian
                    AddSkill 17, 0  ' Focus
                    AddSkill 8, 0   ' Healing
                Case 11 ' Myth Walker
                    AddSkill 18, 0  ' Swordplay
                Case 12 ' Outlander
                    AddSkill Int(Rnd * 19) + 2, Int(Rnd * 20)
            End Select
        End If
    Next c
   ' Que up skills list for guild
    For c = 0 To 14
        If (Player.i(26) And Bit(c)) > 0 Then
            Select Case c
                Case 0  ' Knight/Guard
                    AddSkill 18, 0  ' Swordplay
                    AddSkill 20, 0  ' Weapon Lore
                Case 1  ' Thief
                    AddSkill 5, 0   ' Thieving
                    AddSkill 14, 0  ' Picklocks
                    AddSkill 12, 0  ' Sneak
                Case 2  ' Wizard
                    AddSkill 1, 0   ' Sorcery
                    'Fire, Magic, Mind and Knowledge, Illusions, Energy
                    Player.i(35) = Player.i(35) Or Bit(5) Or Bit(8) Or Bit(9) Or Bit(10) Or Bit(11)
                Case 3  ' Ranger
                    AddSkill 7, 0   ' First Aid
                    AddSkill 11, 0  ' Leap
                    AddSkill 19, 0  ' Animal Lore
               Case 4  ' Druid
                    AddSkill 1, 0   ' Sorcery
                    ' Animal Lore, Weather, Time and Space
                    AddSkill 19, 0  ' Animal Lore
                    Player.i(35) = Player.i(35) Or Bit(6) Or Bit(3) Or Bit(12)
                Case 5  ' Cleric
                    AddSkill 1, 0   ' Sorcery
                    ' Healing , Pain, Undead, Protection
                    Player.i(35) = Player.i(35) Or Bit(0) Or Bit(1) Or Bit(2) Or Bit(7)
                    AddSkill 8, 0   ' Healing
                    AddSkill 9, 0   ' Turning
                Case 6  ' Monk
                    AddSkill 11, 0  ' Martial Arts
                    AddSkill 17, 0  ' Focus
                    AddSkill 11, 0  ' Leap
               Case 7  ' Alchemist
                    AddSkill 1, 0   ' Sorcery
                    ' Alchemy, Runes
                    Player.i(35) = Player.i(35) Or Bit(4) Or Bit(13)
                    AddSkill 6, 0   ' First Aid
            End Select
        End If
    Next c
End Sub
Private Sub MakeCharWealth(ModWealth As Integer)
    Dim BP As Integer, Cost As Integer
    Dim Fear As Integer, Pride As Integer, Greed As Integer
    Select Case ModWealth
        Case 0
            Greed = 2: Pride = 0: Fear = 2
            BP = 25: Cost = 50
        Case 1
            Greed = 3: Pride = 0: Fear = 1
            BP = 75: Cost = 100
        Case 2
            Greed = 5: Pride = 5: Fear = 5
            BP = 100: Cost = 150
    End Select
    Player.i(34) = Player.i(34) + BP
    Player.i(21) = Player.i(21) + Greed
    Player.i(23) = Player.i(23) + Pride
    Player.i(25) = Player.i(25) + Fear
    Player.i(43) = Player.i(43) + Cost
End Sub
Private Sub MakeCharSave()
    Dim FileNum As Integer, c As Integer
    Dim NextFile As String
    Dim Zero As Integer, One As Integer
    Screen.MousePointer = 11    ' Hourglass
    ' Find next available roster number
    NextFile = Dir(App.Path & "\dv\roster.*")
    c = 1
    Do While Len(NextFile) > 0
        NextFile = App.Path & "\dv\" & NextFile
        c = c + 1
        NextFile = Dir
    Loop
    NextFile = App.Path & "\dv\roster." & Format$(c, "000")
    FileNum = FreeFile
    Open NextFile For Binary Access Write As FileNum
    ' Write out character file
    Put FileNum, , Player
    ' Create money item
    TempItem.Name = "Bronze Piece"
    TempItem.i(0) = 228
    TempItem.i(5) = Player.i(34)
    TempItem.i(6) = Player.i(34) - 1
    TempItem.i(7) = Int(Player.i(5) / 100)
    TempItem.i(8) = Int(Player.i(5) / 10)
    TempItem.i(16) = 14
    ' Write out 1 item, 0 events and 0 text
    Zero = 0: One = 1
    Put FileNum, , One
    Put FileNum, , Zero
    Put FileNum, , Zero
    Put FileNum, , TempItem
    ' Close charcter file
    Close #FileNum
    ' Set back to default
    Screen.MousePointer = 0     ' Default pointer
End Sub

Private Sub MakeCharGuild(ModGuild As Integer)
    Dim Power As Integer, Speed As Integer, Mental As Integer
    Dim HP As Integer, Skill As Integer
    ' Check if guild adding not different, quit.
    If Player.i(26) = (Player.i(26) Or Bit(ModGuild)) Then
        Exit Sub
    End If
    Player.i(26) = Player.i(26) Or Bit(ModGuild)
    ' Modifies player stats based on Guild as below
    Select Case ModGuild
        Case 0      ' Knight
            HP = 24: Skill = 2000
            Power = 1: Speed = 0: Mental = -1
        Case 1      ' Thief
            HP = 16: Skill = 1850
            Power = 0: Speed = 1: Mental = 0
        Case 2      ' Wizard
            HP = 12: Skill = 2500
            Power = -1: Speed = 0: Mental = 1
        Case 3      ' Ranger
            HP = 20: Skill = 2200
            Power = 0: Speed = 0: Mental = 0
        Case 4      ' Druid
            HP = 16: Skill = 2150
            Power = 1: Speed = -1: Mental = 0
        Case 5      ' Cleric
            HP = 14: Skill = 2150
            Power = 0: Speed = -1: Mental = 1
        Case 6      ' Monk
            HP = 18: Skill = 1850
            Power = -1: Speed = 1: Mental = 0
        Case 7      ' Alchemist
            HP = 14: Skill = 2200
            Power = 0: Speed = 0: Mental = 0
    End Select
    Player.i(9) = Player.i(9) + Power
    Player.i(12) = Player.i(12) + Speed
    Player.i(15) = Player.i(15) + Mental
    ' If HP already set by previous Guild, then average
    If Player.i(2) > 0 Then
        Player.i(2) = CInt((Player.i(2) + HP) / 2)
    Else
        Player.i(2) = HP
    End If
    ' Set HP Now and Max equal to HP Base
    Player.i(3) = Player.i(2)
    Player.i(4) = Player.i(2)
    ' If Skill Points not set by previous Guild, then add
    If Player.i(43) > 1000 Then
        Player.i(43) = Player.i(43) + Skill - 1000
    Else
        Player.i(43) = Skill
    End If
End Sub

Public Sub GoAsk()
    Dim c As Integer, Selection As Integer
    ' Set current answer and cost from Realm form
'    Selection = frmRealm.Answer
'    Select Case AskSeq
'        Case 1  ' Intro
'            Answer(0) = "Click on the map and choose from where your father hails."
'            Answer(1) = Q & "My father was " & AOrAn(Race(Selection)) & Trim(Race(Selection)) & "." & Q
'            Answer(2) = Q & "You choose where my father is from." & Q
'            Answer(3) = Q & "I don't want to build a character now." & Q
'        Case 2  ' Father's Race
'            Answer(0) = "Now we know the origin of your father, " & _
'                "you must also choose from where your mother hails."
'            Answer(1) = Q & "My mother was " & AOrAn(Race(Selection)) & Trim(Race(Selection)) & "." & Q
'            Answer(2) = Q & "I don't know where my mother is from." & Q
'            Answer(3) = Q & "I want to change where my father is from." & Q
'        Case 3  ' Choose Riches
'            Answer(0) = "Now answer me this: was your father rich in this world?"
'            Answer(1) = Q & "No, he was rather poor." & Q
'            Answer(2) = Q & "Somewhat rich, I would say" & Q
'            Answer(3) = Q & "Very well off indeed!" & Q
'        Case 4  ' Choose a Guild
'            Answer(0) = "You may choose to belong to one of these Guilds."
'            Answer(1) = Q & "I will belong to the " & GuildName(Selection) & "." & Q
'            Answer(2) = Q & "I do not belong to a Guild." & Q
'            Answer(3) = Q & "I'd like to start over with this character." & Q
'        Case 5  ' Choose Skills
'            Answer(0) = "You may choose X more skills for your character."
'            Answer(1) = Q & "I will also have the skill " & Skills(Selection) & "." & Q
'            Answer(2) = Q & "You may decide my other skills." & Q
'            Answer(3) = Q & "I have no further skills." & Q
'        Case 6  ' Choose Picture
'            Answer(0) = "You may choose one of the above pictures to represent you."
'            Answer(1) = Q & "I will look like this in the game." & Q
'            Answer(2) = Q & "Show me some more pictures." & Q
'            Answer(3) = Q & "Show me that last picture again." & Q
'        Case 7  ' Choose Name
'            Answer(0) = "Finally, you will need a name."
'            Answer(1) = Q & "I will be called this: " & Q
'            Answer(2) = ""
'            Answer(3) = Q & "Please choose an appropriate name for me." & Q
'        Case 8  ' Closing remarks
'            Answer(0) = Trim(Player.Name) & " will be in the Adventurer's Inn. " & _
'                "Go there to have this one join your party of adventurers. Now, " & _
'                "what would you like to do?"
'            Answer(1) = Q & "Save this character and make another." & Q
'            Answer(2) = Q & "Save this character and exit to menu." & Q
'            Answer(3) = Q & "Forget this character and make another." & Q
'    End Select
'    ' Show current cost of PC
'    'lblCost.Caption = "Cost: " & Format(Player.i(43), "####0")
'    'lblCost2.Caption = lblCost.Caption
'    ' Populate labels with answers
'    'lblQues.Caption = Answer(0)
'    'lblQues2.Caption = lblQues.Caption
'    For c = 0 To 2
'        lblText(c).Caption = Answer(c + 1)
'        lblText2(c).Caption = Answer(c + 1)
'    Next c
'    ' Show text box
'    If Answer(2) = "" Then
'        txtEnter.Visible = True
'    Else
'        txtEnter.Visible = False
'    End If
End Sub
Public Sub GoReply()
    Dim Selection As Integer, Cost As Integer
    ' Set current answer and cost from Realm form
'    Selection = frmRealm.Answer
'    Cost = frmRealm.Cost
'    Select Case AskSeq
'        Case 0 ' Intro
'            ' Make new character and clear face picture
'            MakeCharNew
'            picChar.Cls
'            frmRealm.ListKingdoms
'            AskSeq = 1
'        Case 1  ' Father's Race
'            Select Case Reply
'                Case 0, 1
'                    ' If DM is to choose, roll random.
'                    If Reply = 1 Then
'                        Selection = Int(Rnd * 12)
'                    End If
'                    MakeCharRace Selection, Cost
'                    frmRealm.ListKingdoms
'                    AskSeq = 2
'                Case 2
'                    frmRealm.Hide
'                    frmBuildPC.Hide
'                    frmGM.Show 1
'            End Select
'        Case 2  ' Mother's Race
'            Select Case Reply
'                Case 0, 1
'                    ' If DM is to choose, roll random.
'                    If Reply = 1 Then
'                        Reply = Int(Rnd * 12)
'                    End If
'                    MakeCharRace Reply, Cost
'                    MakeCharSkills
'                    AskSeq = 3
'                Case 2
'                    AskSeq = 0
'                    GoReply
'            End Select
'        Case 3  ' Riches
'            Select Case Reply
'                Case 0, 1, 2
'                    MakeCharWealth Reply
'                    frmRealm.ListGuilds
'                    AskSeq = 4
'            End Select
'        Case 4  ' Guild
'            Select Case Reply
'                Case 0, 1, 2
'                    If Reply = 1 Then
'                        Reply = Int(Rnd * 7)
'                    End If
'                    MakeCharGuild Reply
'                    frmRealm.ListSkills
'                    AskSeq = 5
'            End Select
'        Case 5  ' Add Skills
'            Select Case Reply
'                Case 0, 1
'                    If Reply = 1 Then
'                        Reply = Int(Rnd * 19) + 2
'                    End If
'                    AddSkill Reply, 0
'                    frmRealm.ListPictures
'                    AskSeq = 6
'                Case 2
'                    frmRealm.ListPictures
'                    AskSeq = 6
'            End Select
'        Case 6  ' Choose Picture
'            Select Case Reply
'                Case 0  ' Picked Picture
'                    Player.i(44) = Selection
'                    AskSeq = 7
'                Case 1  ' Next picture
'                    frmRealm.ShowNextPicture True
'                    AskSeq = 6
'                Case 2  ' Back a picture
'                    frmRealm.ShowNextPicture False
'                    AskSeq = 6
'            End Select
'        Case 7  ' Chose Name
'            Select Case Reply
'                Case 0, 2
'                    'If Reply = 0 Then
'                    '    Player.Name = Trim(Mid(txtEnter.Text, 1, 30))
'                    'Else
'                    '    Player.Name = MakeCharName
'                    'End If
'                    AskSeq = 8
'            End Select
'        Case 8  ' Ending answers
'            Select Case Reply
'                Case 0, 1
'                    'MakeCharSave
'                    If Reply = 0 Then
'                        AskSeq = 0
'                        GoReply
'                    End If
'                Case 2
'                    ' Don't save character.
'                    AskSeq = 0
'                    GoReply
'            End Select
'    End Select
'    GoAsk
End Sub

Private Sub InitGame()
    Dim c As Integer
    LastChoice = -1
    modParty.SetUpRace Race
    lstRace.AddItem "Pure Bred"
    For c = 0 To 12
        lstRace.AddItem Race(c)
    Next c
    modParty.SetUpGuildName GuildName
    modParty.SetUpSkills Skills
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lblAction_Click(Index As Integer)
    FlickText lblAction(Index)
    DoAction Index
End Sub

Private Sub lblAction_MouseMove(Index As Integer, Button As Integer, Shift As Integer, X As Single, Y As Single)
    If LastChoice <> Index Then
        If LastChoice > -1 Then
            lblAction(LastChoice).ForeColor = &HC0C0C0
            lblAction(LastChoice).Refresh
        End If
        LastChoice = Index
        lblAction(Index).ForeColor = RGB(255, 255, 0)
        lblAction(Index).Refresh
    End If
End Sub

Private Sub lblPC_Click(Index As Integer)
    BuildStat Index
End Sub

Private Sub BuildStat(StatToBuild As Integer)
    Select Case StatToBuild
        Case 0  ' Name
            txtName.Visible = True
        Case 1  ' Race
            lstRace.Visible = True
    End Select
End Sub

Private Sub lstRace_Click()
    If lstRace.SelCount > 1 Then
        lstRace.Visible = False
    End If
End Sub

Private Sub txtName_KeyPress(KeyAscii As Integer)
    If KeyAscii = vbKeyReturn Then
        txtName.Visible = False
    End If
End Sub
