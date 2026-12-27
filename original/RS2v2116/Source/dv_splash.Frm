VERSION 5.00
Begin VB.Form frmSplash 
   BackColor       =   &H00000000&
   BorderStyle     =   3  'Fixed Dialog
   ClientHeight    =   3015
   ClientLeft      =   1125
   ClientTop       =   1860
   ClientWidth     =   7485
   ControlBox      =   0   'False
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   3015
   ScaleWidth      =   7485
   ShowInTaskbar   =   0   'False
   Begin VB.Image imgSplash 
      Enabled         =   0   'False
      Height          =   3000
      Left            =   0
      Picture         =   "dv_splash.frx":0000
      Stretch         =   -1  'True
      Top             =   0
      Width           =   7500
   End
End
Attribute VB_Name = "frmSplash"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub Form_Activate()
    Dim c As Integer
    ' SWP_NOMOVE = 2, SWP_NOSIZE = 1, FLAGS = SWPNO_MOVE Or SWP_NOSIZE (3)
    ' HWND_TOPMOST = -1, HWND_NOTOPMOST = -2
    c = SetWindowPos(frmSplash.hwnd, -1, 0, 0, 0, 0, 3)
End Sub

Private Sub Form_Click()
    Screen.MousePointer = 11    ' Hourglass
    frmSplash.Enabled = False
    frmGM.Show
    Screen.MousePointer = 0    ' Default
    Unload frmSplash
End Sub

Private Sub Form_KeyPress(KeyAscii As Integer)
    Screen.MousePointer = 11    ' Hourglass
    frmSplash.Enabled = False
    frmGM.Show
    Screen.MousePointer = 0    ' Default
    Unload frmSplash
End Sub

Private Sub Form_Load()
    ' Center form
    frmSplash.Left = (Screen.Width - frmSplash.Width) / 2
    frmSplash.Top = (Screen.Height - frmSplash.Height) / 2
    ' Play intro song
    PlayWAV "intro3a", False
End Sub








