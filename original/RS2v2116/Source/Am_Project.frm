VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmProject 
   ClientHeight    =   5160
   ClientLeft      =   60
   ClientTop       =   45
   ClientWidth     =   7485
   ControlBox      =   0   'False
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   Moveable        =   0   'False
   ScaleHeight     =   344
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   499
   Begin VB.PictureBox picSign 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00000000&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   480
      Left            =   5430
      Picture         =   "Am_Project.frx":0000
      ScaleHeight     =   32
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   32
      TabIndex        =   8
      Top             =   1080
      Visible         =   0   'False
      Width           =   480
   End
   Begin VB.PictureBox picMap 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00000000&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   660
      Index           =   0
      Left            =   4080
      ScaleHeight     =   44
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   48
      TabIndex        =   3
      Top             =   120
      Visible         =   0   'False
      Width           =   720
   End
   Begin VB.PictureBox picCMap 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H000000C0&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   660
      Index           =   0
      Left            =   5790
      ScaleHeight     =   44
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   44
      TabIndex        =   2
      Top             =   120
      Visible         =   0   'False
      Width           =   660
   End
   Begin VB.PictureBox picBlack 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   840
      Left            =   4020
      ScaleHeight     =   56
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   56
      TabIndex        =   4
      Top             =   1620
      Visible         =   0   'False
      Width           =   840
   End
   Begin VB.PictureBox picItem 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H000000C0&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   660
      Left            =   4920
      ScaleHeight     =   44
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   48
      TabIndex        =   1
      Top             =   120
      Visible         =   0   'False
      Width           =   720
   End
   Begin ComctlLib.TreeView tvwProject 
      Height          =   2070
      Left            =   30
      TabIndex        =   0
      Top             =   2865
      Width           =   3870
      _ExtentX        =   6826
      _ExtentY        =   3651
      _Version        =   327682
      HideSelection   =   0   'False
      Indentation     =   0
      LabelEdit       =   1
      LineStyle       =   1
      Sorted          =   -1  'True
      Style           =   7
      ImageList       =   "imgProject"
      Appearance      =   1
   End
   Begin ComctlLib.TreeView tvwTome 
      Height          =   1890
      Left            =   45
      TabIndex        =   5
      Top             =   540
      Width           =   3870
      _ExtentX        =   6826
      _ExtentY        =   3334
      _Version        =   327682
      HideSelection   =   0   'False
      Indentation     =   0
      LabelEdit       =   1
      LineStyle       =   1
      Sorted          =   -1  'True
      Style           =   7
      ImageList       =   "imgProject"
      Appearance      =   1
   End
   Begin VB.Label lblProjectTome 
      Alignment       =   2  'Center
      BackColor       =   &H80000002&
      Caption         =   "Label1"
      ForeColor       =   &H80000009&
      Height          =   255
      Left            =   0
      TabIndex        =   7
      Top             =   0
      Width           =   3855
   End
   Begin VB.Label lblProjectArea 
      Alignment       =   2  'Center
      BackColor       =   &H80000002&
      ForeColor       =   &H80000009&
      Height          =   255
      Left            =   60
      TabIndex        =   6
      Top             =   2520
      Width           =   3855
   End
   Begin ComctlLib.ImageList imgProject 
      Left            =   4140
      Top             =   900
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      ImageWidth      =   16
      ImageHeight     =   16
      MaskColor       =   128
      _Version        =   327682
      BeginProperty Images {0713E8C2-850A-101B-AFC0-4210102A8DA7} 
         NumListImages   =   7
         BeginProperty ListImage1 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_Project.frx":0842
            Key             =   "ClosedFile"
         EndProperty
         BeginProperty ListImage2 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_Project.frx":0954
            Key             =   "OpenFile"
         EndProperty
         BeginProperty ListImage3 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_Project.frx":0A66
            Key             =   "Globe"
         EndProperty
         BeginProperty ListImage4 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_Project.frx":0B78
            Key             =   "Exe"
         EndProperty
         BeginProperty ListImage5 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_Project.frx":0C8A
            Key             =   "Doc"
         EndProperty
         BeginProperty ListImage6 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_Project.frx":0D9C
            Key             =   "Text"
         EndProperty
         BeginProperty ListImage7 {0713E8C3-850A-101B-AFC0-4210102A8DA7} 
            Picture         =   "Am_Project.frx":0EAE
            Key             =   "Book"
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmProject"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim MouseClick As Integer, Drag As Integer
Dim ClickX As Integer, ClickY As Integer
Dim Sizing As Integer

Dim PicFile(31) As String
Dim PicFileTime(31) As Double
Dim PicMapFile(7) As String
Dim PicMapTime(7) As Double
Dim PicMapScale(7) As Double

Const bdMaxItemPics As Integer = 48
Dim ItemPicFile(bdMaxItemPics) As String
Dim ItemPicTime(bdMaxItemPics) As Double
Dim ItemPicWidth(bdMaxItemPics) As Byte
Dim ItemPicHeight(bdMaxItemPics) As Byte

Public AreaList As New Collection
Public TomeList As New Collection

Const PicSize As Integer = 1

Public Function GetItemPicHeight(Index As Integer) As Byte
    GetItemPicHeight = ItemPicHeight(Index)
End Function

Public Function GetItemPicWidth(Index As Integer) As Byte
    GetItemPicWidth = ItemPicWidth(Index)
End Function

Private Sub InitGame()
    ' Set up default Item picture size (bdMaxItemPics Pictures)
    picItem.Width = 32 * bdMaxItemPics
    picItem.Height = 64
End Sub

Public Sub LoadDarkTile(MapScale As Double)
    ' Load and sets Tiles for Map
    Dim Height As Integer, Width As Integer
    Dim bmTiles As BITMAPINFO, hMemTiles As Long, TransparentRGB As Long
    Dim lpMem As Long, rc As Long
    ' Load TileSet bitmap
    ReadBitmapFile App.Path & "\data\stock\darktile.bmp", bmTiles, hMemTiles, TransparentRGB
    ' Make a copy of the current palette for the picture
    frmMDI.ShowMsg "Loading Map...."
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemTiles)
    Width = bmTiles.bmiHeader.biWidth
    Height = bmTiles.bmiHeader.biHeight
    picBlack.Width = Width * MapScale
    picBlack.Height = Height * MapScale
    ' Set it up for painting
    rc = SetStretchBltMode(picBlack.hdc, 3)
    frmMDI.ShowMsg "Loading Map....."
    ' Writes out normal tiles (black border) to upper left.
    rc = StretchDIBits(picBlack.hdc, 0, 0, Width * MapScale, Height * MapScale, _
        0, 0, Width, Height, ByVal lpMem, bmTiles, DIB_RGB_COLORS, SRCCOPY)
    ' Release memory
    picBlack.Refresh
    rc = GlobalUnlock(hMemTiles)
    rc = GlobalFree(hMemTiles)
End Sub

Public Sub LoadMapPic(ByRef MapX As Map, MapScale As Double)
    ' Load and sets Tiles for Map
    Dim c As Integer, k As Integer, i As Integer, FileName As String
    Dim Height As Integer, Width As Integer, PicToLoad As Integer
    Dim bmTiles As BITMAPINFO, hMemTiles As Long
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim bmGray As BITMAPINFO
    Dim lpMem As Long, rc As Long, TransparentRGB As Long
    ' If PictureFile already loaded, then return that reference
    LoadDarkTile MapScale
    For c = 0 To 7
        If PicMapFile(c) = MapX.PictureFile And PicMapScale(c) = MapScale Then
            MapX.Pic = c
            PicMapTime(c) = CDbl(Time)
            Exit Sub
        End If
    Next c
    ' Sort to find oldest picture box free
    k = 1: i = 0
    For c = 0 To 7
        If PicMapTime(c) < k Then
            i = c
            k = PicMapTime(c)
        End If
    Next c
    PicToLoad = i
    MapX.Pic = PicToLoad
    If PicMapTime(PicToLoad) = 0 Then
        If PicToLoad > 0 Then
            Load picMap(PicToLoad)
        End If
    End If
    PicMapFile(PicToLoad) = MapX.PictureFile
    PicMapTime(PicToLoad) = CDbl(Time)
    PicMapScale(PicToLoad) = MapScale
    Screen.MousePointer = 11    ' Hourglass
    frmMDI.ShowMsg "Loading Map.."
    ' Load TileSet bitmap
    FileName = Dir(frmMDI.Tome.FullPath & "\" & MapX.PictureFile)
    If FileName = "" Or frmMDI.Tome.FullPath = "" Then
        FileName = App.Path & "\data\graphics\tiles\" & MapX.PictureFile
    Else
        FileName = frmMDI.Tome.FullPath & "\" & MapX.PictureFile
    End If
    ReadBitmapFile FileName, bmTiles, hMemTiles, TransparentRGB
    ' Make a copy of the current palette for the picture
    frmMDI.ShowMsg "Loading Map...."
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemTiles)
    Width = bmTiles.bmiHeader.biWidth
    Height = bmTiles.bmiHeader.biHeight
    picMap(PicToLoad).Width = Width * 2 * MapScale
    picMap(PicToLoad).Height = Height * 2 * MapScale
    ' Then change Pure X color to Pure Black (X is upper left RGB)
    bmBlack = bmTiles
    ChangeColor bmBlack, TransparentRGB, 0, 0, 0
    ' Set it up for painting
    rc = SetStretchBltMode(picMap(PicToLoad).hdc, 3)
    frmMDI.ShowMsg "Loading Map....."
    ' Writes out normal tiles (black border) to upper left.
    rc = StretchDIBits(picMap(PicToLoad).hdc, 0, 0, Width * MapScale, Height * MapScale, _
        0, 0, Width, Height, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    ' Repaint with a transparent color
    frmMDI.ShowMsg "Loading Map......"
    ' Writes out flip version to upper right
    rc = StretchBlt(picMap(PicToLoad).hdc, Width * MapScale, 0, Width * MapScale, Height * MapScale, _
        picMap(PicToLoad).hdc, Width * MapScale - 1, 0, -Width * MapScale, Height * MapScale, SRCCOPY)
    ' Convert to Mask and copy to picMap (pure Blue is the mask color)
    MakeMask bmTiles, bmMask, TransparentRGB
    frmMDI.ShowMsg "Loading Map......."
    ' Writes out mask version to mid-left
    rc = StretchDIBits(picMap(PicToLoad).hdc, 0, Height * MapScale, Width * MapScale, Height * MapScale, _
        0, 0, Width, Height, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    frmMDI.ShowMsg "Loading Map........"
    ' Writes out flip mask to mid-right
    rc = StretchBlt(picMap(PicToLoad).hdc, Width * MapScale, Height * MapScale, Width * MapScale, Height * MapScale, _
        picMap(PicToLoad).hdc, Width * MapScale - 1, Height * MapScale, -Width * MapScale, Height * MapScale, SRCCOPY)
    ' Release memory
    picMap(PicToLoad).Refresh
    frmMDI.ShowMsg "Loading Map.........."
    rc = GlobalUnlock(hMemTiles)
    rc = GlobalFree(hMemTiles)
    frmMDI.ShowMsg ""
    Screen.MousePointer = 0    ' Default
End Sub

Public Sub LoadItemPic(ByRef ItemX As Item)
    Dim FileName As String
    Dim c As Integer, i As Integer, PicToLoad As Integer
    Dim x As Integer, y As Integer, k As Double
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, hMem As Long, rc As Long, TransparentRGB As Long
    Dim Width As Integer, Height As Integer
    ' If PictureFile already loaded, then return that reference
    For c = 1 To bdMaxItemPics
        If ItemPicFile(c) = ItemX.PictureFile Then
            ItemX.Pic = c
            ItemPicTime(c) = CDbl(Time)
            Exit Sub
        End If
    Next c
    ' Sort to find oldest picture box free
    k = 1: i = 0
    For c = 1 To bdMaxItemPics
        If ItemPicTime(c) < k Then
            i = c
            k = ItemPicTime(c)
        End If
    Next c
    PicToLoad = i
    ItemPicFile(PicToLoad) = ItemX.PictureFile
    ItemPicTime(PicToLoad) = CDbl(Time)
    ' Load Bitmap
    FileName = Dir(frmMDI.Tome.FullPath & "\" & ItemX.PictureFile)
    If FileName = "" Then
        FileName = App.Path & "\Data\Graphics\Items\" & ItemX.PictureFile
    Else
        FileName = frmMDI.Tome.FullPath & "\" & ItemX.PictureFile
    End If
    ReadBitmapFile FileName, bmBlack, hMem, TransparentRGB
    ' Convert to Mask (pure Blue is the mask color)
    MakeMask bmBlack, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMem)
    Width = Int(bmBlack.bmiHeader.biWidth)
    Height = Int(bmBlack.bmiHeader.biHeight)
    ' Store Height/Width of Item Picture
    Select Case Height
        Case 0 To 32: ItemPicHeight(PicToLoad) = 32
        Case 33 To 64: ItemPicHeight(PicToLoad) = 64
        Case Else: ItemPicHeight(PicToLoad) = 96
    End Select
    Select Case Width
        Case 0 To 32: ItemPicWidth(PicToLoad) = 32
        Case Else: ItemPicWidth(PicToLoad) = 64
    End Select
    ' Center the Item Picture
    x = 32 * PicToLoad - 32 + (ItemPicWidth(PicToLoad) - Width) / 2
    y = (ItemPicHeight(PicToLoad) - Height) / 2
    ' Paint micro size for map object
    rc = SetStretchBltMode(picItem.hdc, 3)
    rc = StretchDIBits(picItem.hdc, x, y, ItemPicWidth(PicToLoad) / 3, ItemPicHeight(PicToLoad) / 3, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchDIBits(picItem.hdc, x, y + 32, ItemPicWidth(PicToLoad) / 3, ItemPicHeight(PicToLoad) / 3, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    picItem.Refresh
    ' Release memory
    rc = GlobalUnlock(hMem)
    rc = GlobalFree(hMem)
    ' Return pointer to PictureBox
    ItemX.Pic = PicToLoad
End Sub

Public Sub LoadCreaturePic(ByRef CreatureX As Creature)
    Dim c As Integer, i As Integer, k As Double, FileName As String
    Dim PicToLoad As Integer
    Dim x As Integer, y As Integer
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, hMem As Long, rc As Long, TransparentRGB As Long
    Dim Width As Integer, Height As Integer
    Dim PartyWidth As Integer, PartyHeight As Integer
    ' If PictureFile is bones, then skip all this
    If CreatureX.PictureFile = "bones.bmp" Or CreatureX.PictureFile = "" Then
        PicToLoad = 0
    Else
        ' If PictureFile already loaded, then return that reference
        For c = 0 To 31
            If PicFile(c) = CreatureX.PictureFile Then
                CreatureX.Pic = c
                PicFileTime(c) = CDbl(Time)
                Exit Sub
            End If
        Next c
        ' Sort to find oldest picture box free
        k = 1: i = 0
        For c = 0 To 31
            If PicFileTime(c) < k Then
                i = c
                k = PicFileTime(c)
            End If
        Next c
        PicToLoad = i
        If PicFileTime(PicToLoad) = 0 Then
            If PicToLoad > 0 Then
                Load picCMap(PicToLoad)
            End If
        End If
    End If
    PicFile(PicToLoad) = CreatureX.PictureFile
    PicFileTime(PicToLoad) = CDbl(Time)
    ' Load Bitmap
    FileName = Dir(frmMDI.Tome.FullPath & "\" & CreatureX.PictureFile)
    If FileName = "" Then
        FileName = App.Path & "\Data\Graphics\Creatures\" & CreatureX.PictureFile
    Else
        FileName = frmMDI.Tome.FullPath & "\" & CreatureX.PictureFile
    End If
    ReadBitmapFile FileName, bmBlack, hMem, TransparentRGB
    ' Convert to Mask (pure Blue is the mask color)
    MakeMask bmBlack, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMem)
    Width = Int(bmBlack.bmiHeader.biWidth * PicSize)
    Height = Int(bmBlack.bmiHeader.biHeight * PicSize)
    rc = SetStretchBltMode(picCMap(PicToLoad).hdc, 3)
    ' Paint party size picture box
    PartyWidth = CInt(bmBlack.bmiHeader.biWidth * 0.35)
    PartyHeight = CInt(bmBlack.bmiHeader.biHeight * 0.35)
    picCMap(PicToLoad).Width = PartyWidth
    picCMap(PicToLoad).Height = PartyHeight * 2
    rc = SetStretchBltMode(picCMap(PicToLoad).hdc, 3)
    rc = StretchDIBits(picCMap(PicToLoad).hdc, _
        0, 0, PartyWidth, PartyHeight, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchDIBits(picCMap(PicToLoad).hdc, _
        0, PartyHeight, PartyWidth, PartyHeight, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    ' Draw line around party mask picture
    For y = 0 To PartyHeight - 1: For x = 0 To PartyWidth - 1
        rc = GetPixel(picCMap(PicToLoad).hdc, x, y)
        If rc = vbBlack Then
            For c = 0 To 3
                Select Case c
                    Case 0
                        If x < PartyWidth - 1 Then
                            rc = GetPixel(picCMap(PicToLoad).hdc, x + 1, y)
                        End If
                    Case 1
                        If y > 0 Then
                            rc = GetPixel(picCMap(PicToLoad).hdc, x, y - 1)
                        End If
                    Case 2
                        If y < PartyHeight - 1 Then
                            rc = GetPixel(picCMap(PicToLoad).hdc, x, y + 1)
                        End If
                    Case 3
                        If x > 0 Then
                            rc = GetPixel(picCMap(PicToLoad).hdc, x - 1, y)
                        End If
                End Select
                If rc > vbBlack Then
                    rc = SetPixel(picCMap(PicToLoad).hdc, x, y + PartyHeight, vbBlack)
                    Exit For
                End If
            Next c
        End If
    Next x: Next y
    picCMap(PicToLoad).Refresh
    ' Release memory
    rc = GlobalUnlock(hMem)
    rc = GlobalFree(hMem)
    ' Return pointer to PictureBox
    CreatureX.Pic = PicToLoad
End Sub

Public Sub ResizeForm()
    lblProjectTome.Top = 0
    lblProjectTome.Left = 0
    lblProjectTome.Width = Greatest(frmProject.ScaleWidth, 0)
    tvwTome.Top = lblProjectTome.Height + 3
    tvwTome.Left = 0
    tvwTome.Height = Greatest(frmProject.ScaleHeight * 0.3 - lblProjectTome.Height, 0)
    tvwTome.Width = lblProjectTome.Width
    lblProjectArea.Top = lblProjectTome.Height + tvwTome.Height + 5
    lblProjectArea.Left = 0
    lblProjectArea.Width = tvwTome.Width
    tvwProject.Width = tvwTome.Width
    tvwProject.Height = Greatest(Me.ScaleHeight - (lblProjectArea.Top + lblProjectArea.Height) - 5, 0)
    tvwProject.Top = lblProjectTome.Height + tvwTome.Height + lblProjectArea.Height + 8
    tvwProject.Left = 0
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub Form_Resize()
    ResizeForm
End Sub

Private Sub tvwProject_Click()
    frmMDI.SetupMenu AreaList, tvwProject, tvwProject.SelectedItem.Tag
    If MouseClick = vbRightButton Then
        frmMDI.PopupMenu frmMDI.mnuEdit
    End If
End Sub

Private Sub tvwProject_DblClick()
    frmMDI.EditProperties tvwProject.SelectedItem.Tag
End Sub

Private Sub tvwProject_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    MouseClick = Button
End Sub

Private Sub tvwProject_NodeClick(ByVal Node As ComctlLib.Node)
    Dim c As Integer, EncounterX As Encounter, x As Integer, y As Integer, k As Integer
    If frmMDI.ParseTag(Node.Tag) = bdEditEncounter Then
        If frmMDI.ParseTag(Node.Parent.Parent.Tag) = bdEditMap Then
            ' If MapX.Graphic is open, repaint it.
            For c = 0 To Forms.Count - 1
                If Forms(c).Tag = Node.Parent.Parent.Tag & "Graphic" Then
                    ' If in Encounter Paint mode (3 is that level of painting)
                    If Forms(c).PaintLevel = 3 Then
                        frmMDI.SetupMenu AreaList, tvwProject, tvwProject.SelectedItem.Tag
                        Set EncounterX = frmMDI.ObjectListX(Node.Tag)
                        ' Set Map's Encounter ComboBox to that Encounter
                        Forms(c).ListEncounters
                        For k = 0 To Forms(c).cmbEncounters.ListCount
                            If Forms(c).cmbEncounters.List(k) = EncounterX.Name Then
                                Forms(c).cmbEncounters.ListIndex = k
                            End If
                        Next k
                        ' Find Encounter
                        For x = 0 To Forms(c).MapX.Width: For y = 0 To Forms(c).MapX.Height
                            If Forms(c).MapX.EncPointer(x, y) = EncounterX.Index Then
                                Forms(c).CenterMap x, y
                                Forms(c).DrawMap
                                Exit Sub
                            End If
                        Next y: Next x
                    End If
                End If
            Next c
        End If
    End If
End Sub

Private Sub tvwTome_Click()
    frmMDI.SetupMenu TomeList, tvwTome, tvwTome.SelectedItem.Tag
    If MouseClick = vbRightButton Then
        frmMDI.PopupMenu frmMDI.mnuEdit
    End If
End Sub

Private Sub tvwTome_DblClick()
    frmMDI.EditProperties tvwTome.SelectedItem.Tag
End Sub

Private Sub tvwTome_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    MouseClick = Button
End Sub
