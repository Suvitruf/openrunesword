VERSION 5.00
Begin VB.Form frmMicroMap 
   BorderStyle     =   3  'Fixed Dialog
   ClientHeight    =   2520
   ClientLeft      =   2955
   ClientTop       =   2805
   ClientWidth     =   5040
   ControlBox      =   0   'False
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   168
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   336
   ShowInTaskbar   =   0   'False
   Begin VB.PictureBox picMicroMap 
      AutoRedraw      =   -1  'True
      BackColor       =   &H00000000&
      Height          =   2520
      Left            =   0
      ScaleHeight     =   164
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   332
      TabIndex        =   0
      Top             =   0
      Width           =   5040
      Begin VB.Shape shpScreen 
         BorderColor     =   &H0000FFFF&
         Height          =   375
         Left            =   2220
         Top             =   900
         Width           =   495
      End
   End
End
Attribute VB_Name = "frmMicroMap"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Public Sub ShowMap()
    Dim X As Integer, Y As Integer
    Dim AtX As Integer, AtY As Integer
    Screen.MousePointer = 11    ' Hourglass
    shpScreen.width = frmMain.ScaleWidth / 12
    shpScreen.height = frmMain.ScaleHeight / 12
    shpScreen.Top = (picMicroMap.height - shpScreen.height - (frmMain.ScaleHeight / 24)) / 2
    shpScreen.Left = (picMicroMap.width - shpScreen.width - (frmMain.ScaleWidth / 16)) / 2
    picMicroMap.Cls
    For X = 0 To 40
        For Y = 0 To 80
            AtY = Greatest(Least(Y + MapTop + MapTop Mod 2 - 30, 255), 0)
            AtX = Greatest(Least(X + MapLeft - 15, 127), 0)
            If Map(AtX, AtY).Map And Bit(7) Then
                ' 3x2 Tiles
                'picMicroMap.Line (X * 4 + 2 * (Y Mod 2), Y + 1)-Step(3, 0), TileSet(Map(X, Y).Tile).Color
                'picMicroMap.PSet (X * 4 + 2 * (Y Mod 2) + 1, Y), TileSet(Map(X, Y).Tile).Color
                ' 6x4 Tiles
                picMicroMap.Line (X * 8 + 1 + 4 * (Y Mod 2), Y * 2 + 1)-Step(5, 1), TileSet(Map(AtX, AtY).Tile).Color, B
                picMicroMap.Line (X * 8 + 3 + 4 * (Y Mod 2), Y * 2)-Step(1, 3), TileSet(Map(AtX, AtY).Tile).Color, B
            End If
        Next Y
    Next X
    picMicroMap.Refresh
    Screen.MousePointer = 0     ' Default
End Sub


