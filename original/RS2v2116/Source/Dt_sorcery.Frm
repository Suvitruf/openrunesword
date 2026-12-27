VERSION 5.00
Begin VB.Form frmSorcery 
   BorderStyle     =   3  'Fixed Dialog
   ClientHeight    =   5010
   ClientLeft      =   1965
   ClientTop       =   2355
   ClientWidth     =   5835
   ControlBox      =   0   'False
   ForeColor       =   &H00C0C0C0&
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   Picture         =   "Dt_sorcery.frx":0000
   ScaleHeight     =   334
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   389
   ShowInTaskbar   =   0   'False
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   ">>"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H0000FFFF&
      Height          =   255
      Index           =   2
      Left            =   4305
      TabIndex        =   27
      Top             =   4455
      Width           =   1290
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "<<"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H0000FFFF&
      Height          =   255
      Index           =   1
      Left            =   2820
      TabIndex        =   26
      Top             =   4455
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   ">>"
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
      Height          =   255
      Index           =   10
      Left            =   4275
      TabIndex        =   25
      Top             =   4485
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "<<"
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
      Height          =   255
      Index           =   9
      Left            =   2790
      TabIndex        =   24
      Top             =   4485
      Width           =   1290
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Cancel"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H0000FFFF&
      Height          =   255
      Index           =   0
      Left            =   225
      TabIndex        =   22
      Top             =   4455
      Width           =   1290
   End
   Begin VB.Label lblSpell 
      BackStyle       =   0  'Transparent
      Caption         =   "AntiMagic"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0FFFF&
      Height          =   630
      Index           =   7
      Left            =   3090
      TabIndex        =   21
      Top             =   3255
      Width           =   2265
   End
   Begin VB.Label lblSpell 
      BackStyle       =   0  'Transparent
      Caption         =   "Shatterglass"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0FFFF&
      Height          =   630
      Index           =   6
      Left            =   3060
      TabIndex        =   20
      Top             =   2595
      Width           =   2265
   End
   Begin VB.Label lblSpell 
      BackStyle       =   0  'Transparent
      Caption         =   "Wither"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0FFFF&
      Height          =   630
      Index           =   5
      Left            =   3090
      TabIndex        =   19
      Top             =   1935
      Width           =   2265
   End
   Begin VB.Label lblSpell 
      BackStyle       =   0  'Transparent
      Caption         =   "Skeleton Key"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0FFFF&
      Height          =   630
      Index           =   4
      Left            =   3060
      TabIndex        =   18
      Top             =   1335
      Width           =   2265
   End
   Begin VB.Label lblSpell 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Rune of Armouring"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0FFFF&
      Height          =   630
      Index           =   3
      Left            =   360
      TabIndex        =   17
      Top             =   3300
      Width           =   2265
   End
   Begin VB.Label lblSpell 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Unguided Magic Missle"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0FFFF&
      Height          =   630
      Index           =   2
      Left            =   390
      TabIndex        =   16
      Top             =   2580
      Width           =   2265
   End
   Begin VB.Label lblSpell 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Manulf's Minute Missles"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0FFFF&
      Height          =   630
      Index           =   1
      Left            =   360
      TabIndex        =   15
      Top             =   1980
      Width           =   2265
   End
   Begin VB.Label lblSpell 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Elber's Sparks"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0FFFF&
      Height          =   630
      Index           =   0
      Left            =   330
      TabIndex        =   14
      Top             =   1320
      Width           =   2265
   End
   Begin VB.Label lblBack 
      BackStyle       =   0  'Transparent
      Caption         =   "AntiMagic"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   630
      Index           =   7
      Left            =   3060
      TabIndex        =   13
      Top             =   3270
      Width           =   2265
   End
   Begin VB.Label lblBack 
      BackStyle       =   0  'Transparent
      Caption         =   "Shatterglass"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   630
      Index           =   6
      Left            =   3030
      TabIndex        =   12
      Top             =   2610
      Width           =   2265
   End
   Begin VB.Label lblBack 
      BackStyle       =   0  'Transparent
      Caption         =   "Wither"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   630
      Index           =   5
      Left            =   3060
      TabIndex        =   11
      Top             =   1950
      Width           =   2265
   End
   Begin VB.Label lblBack 
      BackStyle       =   0  'Transparent
      Caption         =   "Skeleton Key"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   630
      Index           =   4
      Left            =   3030
      TabIndex        =   10
      Top             =   1350
      Width           =   2265
   End
   Begin VB.Label lblBack 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Rune of Armouring"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   630
      Index           =   3
      Left            =   330
      TabIndex        =   9
      Top             =   3300
      Width           =   2265
   End
   Begin VB.Label lblBack 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Unguided Magic Missle"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   630
      Index           =   2
      Left            =   360
      TabIndex        =   8
      Top             =   2580
      Width           =   2265
   End
   Begin VB.Label lblBack 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Manulf's Minute Missles"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   630
      Index           =   1
      Left            =   330
      TabIndex        =   7
      Top             =   1980
      Width           =   2265
   End
   Begin VB.Label lblBook 
      BackStyle       =   0  'Transparent
      Height          =   675
      Index           =   5
      Left            =   4920
      TabIndex        =   6
      Top             =   120
      Width           =   795
   End
   Begin VB.Label lblBook 
      BackStyle       =   0  'Transparent
      Height          =   675
      Index           =   4
      Left            =   3960
      TabIndex        =   5
      Top             =   120
      Width           =   795
   End
   Begin VB.Label lblBook 
      BackStyle       =   0  'Transparent
      Height          =   675
      Index           =   3
      Left            =   3000
      TabIndex        =   4
      Top             =   120
      Width           =   795
   End
   Begin VB.Label lblBook 
      BackStyle       =   0  'Transparent
      Height          =   675
      Index           =   2
      Left            =   2040
      TabIndex        =   3
      Top             =   120
      Width           =   795
   End
   Begin VB.Label lblBook 
      BackStyle       =   0  'Transparent
      Height          =   675
      Index           =   1
      Left            =   1080
      TabIndex        =   2
      Top             =   120
      Width           =   795
   End
   Begin VB.Label lblBook 
      BackStyle       =   0  'Transparent
      Height          =   675
      Index           =   0
      Left            =   180
      TabIndex        =   1
      Top             =   120
      Width           =   735
   End
   Begin VB.Label lblBack 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Elber's Sparks"
      BeginProperty Font 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   630
      Index           =   0
      Left            =   300
      TabIndex        =   0
      Top             =   1320
      Width           =   2265
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Cancel"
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
      Height          =   255
      Index           =   8
      Left            =   195
      TabIndex        =   23
      Top             =   4485
      Width           =   1290
   End
End
Attribute VB_Name = "frmSorcery"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim LastChoice As Integer

Private Sub InitGame()
    LastChoice = -1
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub Label2_Click()

End Sub

Private Sub lblAbort_Click()
    frmSorcery.Hide
End Sub

Private Sub lblBack_MouseMove(Index As Integer, Button As Integer, Shift As Integer, x As Single, y As Single)
    'If LastChoice <> Index Then
    '    lblSpell.Caption = lblBack(Index).Caption
    '    lblSpell.Left = lblBack(Index).Left + 2
    '    lblSpell.Top = lblBack(Index).Top - 2
    '    LastChoice = Index
    '    If Index > 3 Then
    '        lblSpell.Alignment = 0
    '    Else
    '        lblSpell.Alignment = 1
    '    End If
    'End If
End Sub


Private Sub lblCast_Click()
    'FlickText lblCast
    'frmSorcery.Hide
    'frmWheel.Show 1
End Sub


Private Sub lblSpell_Click(Index As Integer)
    FlickText lblSpell(Index)
End Sub


