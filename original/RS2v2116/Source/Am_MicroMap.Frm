VERSION 5.00
Begin VB.Form frmMicroMap 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "MicroMap"
   ClientHeight    =   3915
   ClientLeft      =   1230
   ClientTop       =   2985
   ClientWidth     =   7725
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   261
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   515
   ShowInTaskbar   =   0   'False
   Begin VB.PictureBox picMicroMap 
      AutoRedraw      =   -1  'True
      BackColor       =   &H00000000&
      Height          =   3900
      Left            =   0
      ScaleHeight     =   256
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   512
      TabIndex        =   0
      Top             =   30
      Width           =   7740
      Begin VB.Shape shpScreen 
         BorderColor     =   &H0000FFFF&
         Height          =   375
         Left            =   3120
         Top             =   2700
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
'    Dim x As Integer, y As Integer
'    Screen.MousePointer = 11    ' Hourglass
'    For x = 0 To 127
'        For y = 0 To 255
'            If Map(x, y).Tile > 0 Then
'                ' 3x2 Tiles
'                picMicroMap.Line (x * 4 + 2 * (y Mod 2), y + 1)-Step(3, 0), TileSet(Map(x, y).Tile).Color
'                picMicroMap.PSet (x * 4 + 2 * (y Mod 2) + 1, y), TileSet(Map(x, y).Tile).Color
'                ' 6x4 Tiles
'                'picMicroMap.Line (X * 8 + 1 + 4 * (Y Mod 2) - StartLeft * 8, Y * 2 + 1 - StartTop * 2)-Step(5, 1), TileSet(Map(X, Y).Tile).Color, B
'                'picMicroMap.Line (X * 8 + 3 + 4 * (Y Mod 2) - StartLeft * 8, Y * 2 - StartTop * 2)-Step(1, 3), TileSet(Map(X, Y).Tile).Color, B
'            End If
'        Next y
'    Next x
'    picMicroMap.Refresh
    Screen.MousePointer = 0     ' Default
End Sub


