VERSION 5.00
Begin VB.Form frmGM 
   AutoRedraw      =   -1  'True
   BorderStyle     =   3  'Fixed Dialog
   ClientHeight    =   4350
   ClientLeft      =   2490
   ClientTop       =   2700
   ClientWidth     =   7095
   ControlBox      =   0   'False
   Icon            =   "Dt_gm.frx":0000
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   Picture         =   "Dt_gm.frx":000C
   ScaleHeight     =   290
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   473
   ShowInTaskbar   =   0   'False
   Begin VB.PictureBox picMask 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   1515
      Left            =   1800
      ScaleHeight     =   1515
      ScaleWidth      =   1575
      TabIndex        =   23
      Top             =   4620
      Width           =   1575
   End
   Begin VB.PictureBox picBook 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   1515
      Left            =   60
      ScaleHeight     =   1515
      ScaleWidth      =   1575
      TabIndex        =   22
      Top             =   4620
      Width           =   1575
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "(more)"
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
      Index           =   9
      Left            =   210
      TabIndex        =   20
      Top             =   2340
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Last Saved Game"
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
      Index           =   8
      Left            =   210
      TabIndex        =   18
      Top             =   1980
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Last Saved Game"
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
      Index           =   7
      Left            =   210
      TabIndex        =   16
      Top             =   1620
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Last Saved Game"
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
      Index           =   6
      Left            =   210
      TabIndex        =   14
      Top             =   1260
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Last Saved Game"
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
      Index           =   5
      Left            =   210
      TabIndex        =   12
      Top             =   900
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Come Forth, Eternals! (Save Point One)"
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
      Index           =   4
      Left            =   210
      TabIndex        =   10
      Top             =   540
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Open a New Tome"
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
      Left            =   180
      TabIndex        =   8
      Top             =   3300
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Exit"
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
      Index           =   3
      Left            =   180
      TabIndex        =   6
      Top             =   3990
      Width           =   6750
   End
   Begin VB.Label lblText 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Before you lie the Tomes of History. Which do you open?"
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
      Left            =   180
      TabIndex        =   5
      Top             =   60
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Create Characters"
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
      Index           =   2
      Left            =   180
      TabIndex        =   1
      Top             =   3645
      Width           =   6750
   End
   Begin VB.Label lblTome 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Open Last Bookmark"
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
      Left            =   180
      TabIndex        =   0
      Top             =   2805
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Create Characters"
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
      Index           =   2
      Left            =   150
      TabIndex        =   4
      Top             =   3675
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Open Last Bookmark"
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
      Left            =   150
      TabIndex        =   3
      Top             =   2835
      Width           =   6750
   End
   Begin VB.Label lblText2 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Before you lie the Tomes of History. Which do you open?"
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
      Left            =   150
      TabIndex        =   2
      Top             =   90
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Exit"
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
      Index           =   3
      Left            =   150
      TabIndex        =   7
      Top             =   4020
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Open a New Tome"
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
      Left            =   150
      TabIndex        =   9
      Top             =   3330
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Come Forth, Eternals! (Save Point One)"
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
      Index           =   4
      Left            =   180
      TabIndex        =   11
      Top             =   570
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Last Saved Game"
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
      Index           =   5
      Left            =   180
      TabIndex        =   13
      Top             =   930
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Last Saved Game"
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
      Index           =   6
      Left            =   180
      TabIndex        =   15
      Top             =   1290
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Last Saved Game"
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
      Index           =   7
      Left            =   180
      TabIndex        =   17
      Top             =   1650
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Last Saved Game"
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
      Index           =   8
      Left            =   180
      TabIndex        =   19
      Top             =   2010
      Width           =   6750
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "(more)"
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
      Index           =   9
      Left            =   180
      TabIndex        =   21
      Top             =   2370
      Width           =   6750
   End
End
Attribute VB_Name = "frmGM"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim LastChoice As Integer

Private Sub GoSession(Index As Integer)
    FlickText lblTome(Index)
    Select Case Index
        Case 0  ' Open My Last Bookmark
'            ShowBook
'            frmMain.OpenGame 0
'            frmMain.Show
'            Unload frmGM
        Case 1  ' Open New Tome
            Load frmMain
'            frmMain.OpenGame App.Path & "\world\test.tom"
            frmMain.Show
            Unload frmGM
        Case 2  ' Create Character
        Case 3  ' Exit
            End
     End Select
End Sub

Private Sub ShowBook()
    Dim c As Integer, rc As Long
    For c = 0 To 9
        lblTome(c).Visible = False
        lblBack(c).Visible = False
    Next c
    rc = SetStretchBltMode(frmGM.hdc, 3)
    rc = BitBlt(frmGM.hdc, 0, 0, picMask.Width, picMask.Height, _
        picMask.hdc, 0, 0, SRCAND)
    rc = BitBlt(frmGM.hdc, 0, 0, picBook.Width, picBook.Height, _
        picBook.hdc, 0, 0, SRCPAINT)
    frmGM.Refresh
End Sub

Private Sub LoadBookPicture()
    Dim NewWidth As Integer, NewHeight As Integer
    Dim bmBook As BITMAPINFO, hMemBook As Long
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, rc As Long
    Screen.MousePointer = 11    ' Hourglass
    ' Load Book bitmap
    ReadBitmapFile App.Path & "\lib\stock\book.bmp", bmBook, hMemBook
    ' Make a copy of the current palette for the picture
    bmBlack = bmBook
    ' Then change Pure Blue to Pure Black
    ChangeColor bmBlack, RGB(0, 0, 255), 0, 0, 0
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemBook)
    picBook.Width = bmBook.bmiHeader.biWidth
    picBook.Height = bmBook.bmiHeader.biHeight
    rc = StretchDIBits(picBook.hdc, _
        0, 0, bmBook.bmiHeader.biWidth, bmBook.bmiHeader.biHeight, _
        0, 0, bmBook.bmiHeader.biWidth, bmBook.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    picBook.Refresh
    ' Convert to Mask and copy to picMask (pure Blue is the mask color)
    MakeMask bmBook, bmMask, RGB(0, 0, 255)
    picMask.Width = bmBook.bmiHeader.biWidth
    picMask.Height = bmBook.bmiHeader.biHeight
    rc = StretchDIBits(picMask.hdc, _
        0, 0, bmBook.bmiHeader.biWidth, bmBook.bmiHeader.biHeight, _
        0, 0, bmBook.bmiHeader.biWidth, bmBook.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    picMask.Refresh
    ' Release memory
    rc = GlobalUnlock(hMemBook)
    rc = GlobalFree(hMemBook)
    Screen.MousePointer = 0     ' Default
End Sub

Private Sub InitGame()
    Dim c As Integer
    ' Position GM form in center of screen
    frmGM.Left = (Screen.Width - frmGM.Width) / 2
    frmGM.Top = (Screen.Height - frmGM.Height) / 2
    ' Load Book picture
    LoadBookPicture
    ' Set up list of Tomes can play
    ' Load the Tomes to play
    ' The game is played in the Land Beyond for now. All that takes place in the Realm,
    ' where 12 kingdoms exist, is told to the player. So there is a vast layer of
    ' intrigue behind everything and the Land Beyond is on the fringe. Lotharien Ru
    ' is the story teller, actually participating in some adventures. The main character
    ' is Tul'Shar, though he has many other names, a special Dreamer who has never died.
    ' The 12 kingdoms make up 12 Mortal races: Xal (Barbarians/Assassins), Skandars
    ' (Warrior/Archers/Riders), Landothians (Priest/Monks), Jafra (Royalty), Zurish
    ' (Seaman), Drek (Judges/Darklords), Gauls (Pirates/Bandits/Thieves), Andorians
    ' (Merchants/Cooks), Northmen (Woodsman/Ranger/Viking), Myth Walkers (Leaders/Knights
    ' /Paladins), Faigans (Scribes/Magicians/Wizards), Islanders (Metal Workers/Giants).
    'lblTome(0).Caption = "The Unearthing (758 1st Era)"
    ' Unearthing is the opening of the entombed Eternals, placed there by the One in
    ' eternity past. Eternals are creatures, some of evil, called Destroyers
    ' and some of good, called Builders. They can take any form, often human, and
    ' never age. They can be killed, like any mortal, though not easily, but never
    ' die from poison, or famine, or plague, or any such. Only steel or magic can
    ' slay them, and that only by destroying their heart. Most are insane because of
    ' their imprisonment. They are more creatures than human, but they are wise. They
    ' often speak in riddles and some are said to have the power to grant wishes.
    'lblTome(1).Caption = "Birth and Rebirth (121 2nd Era)"
    ' Birth and Rebirth is the first year of Dreamers, called Fish in slang, a term
    ' of derision. Fish are really mutants, brought about by the awakening of the
    ' Eternals, somehow linked with them, but none know for certain. All Dreamers are
    ' albinoes. In the early years, they were benevolent rulers, nothing more than
    ' very powerful Wizards, through using their power wrecked the Havoc on themselves.
    ' The power was wild in these years. Magic abounds, strange creatures are created
    ' as the Havoc leaks out from Dreamers while they sleep.
    'lblTome(2).Caption = "Come Forth Eternals (412 2nd Era)"
    ' The early time of the Eternals, they began secretly taking over powerful positions
    ' in each kingdom of the Realm. One powerful Eternal, the Unspeakable One, ruled
    ' over the lesser Destroyers. The Dreamers gathered together, lead by Tul'Shar,
    ' the most powerful, and overturned the Destroyers, driving the Unspeakable to
    ' the outer lands --- Beyond the Beyond, a dark plane, in which It was imprisoned.
    ' With It went most, but not all, the Eternals. Some Builders left as well to keep
    ' the Unspeakable locked away, other Destroyers cast their will with Its. Left
    ' in the Land Beyond, mixed in with Mortals, are a few Destroyers and Builders,
    ' though in secret and in seclusion.
    'lblTome(3).Caption = "The First Reign (1019 2nd Era)"
    ' For a time, the Dreamers rule peacefully each kingdom in the Realm. Some political
    ' intrigue here with Mortals, Eternals and most Dreamers become desposts, crushing
    ' the people, ruling with a fist of Black Iron. A few Dreamers remain loyal to the
    ' Way of Honor, using their power for good and taking the Havoc on themselves. Other use
    ' the power and dispense the Havoc on the people and the land. In the end, Mortals
    ' win --- and curse all with magical powers --- Eternals and Dreamers alike.
    'lblTome(4).Caption = "The Time of Darkness"
    ' After the fall of the First Reign is a time of utter chaos. Mortals from all
    ' lands vie for power. Much intrigue, baronies crop up, Lords are made and unmade.
    ' Toward the end, the Council of Seven is formed, with Peralis, Winterobes, Kal,
    ' Aramen Darkened, and 3 others. These rule with great skill and justice for a time.
    ' The 12 kingdoms are ruled by Lord Buel, Duke Fulk the Black, Emperor Thorn and others.
    ' Rumors abound. Peralis is said to be a Fish or even an Eternal. Kal and Aramen break
    ' the Council, forming the Circle of the Eye, a group of power hungry mortals bent
    ' on tyrany. Both become powerful Wizards, but are not Fish nor Eternals. "Fish" is
    ' a common term.  Most Fish are found and killed, others become outlaws. Peralis
    ' disappears, presumed dead. Winterobes flees to the Land Beyond.
    ' "The Second Reign (3rd Era)
    ' Many small, mostly peaceful, kingdoms exist, the discovery of the Eternity Gateway
    ' in Beyond the Beyond, the mile high obilisk, a doorway to "all-power". Several
    ' worshipers of the Unspeakable begin popping up. The Eternals resurface on occasion,
    ' most are now considered gods. The Unspeakable is able to move about freely again,
    ' influencing the ways of Mortals. It seaks entrance to the Eternity Gateway.
    ' Change text in menu to not chosen (grey)
'    For c = 0 To 7
'        lblTome(c).ForeColor = &HC0C0C0
'    Next c
    ' Default last choice to no choice
    LastChoice = -1
End Sub
Private Sub LoadBookmarks()
    Dim c As Integer
'    FileName = Dir(App.Path & "/world/*.tom")
'    For c = 0 To 4
'        OpenGameFile App.Path & "/tome/" & FileName
'        lblTome(c).Caption = Trim(Game.Name)
'        lblBack(c).Caption = lblTome(c).Caption
'        Games(c) = Game.Path
'        FileName = Dir
'        If LenStr(FileName) < 1 Then
'            Exit For
'        End If
'    Next c
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lblTome_Click(Index As Integer)
    GoSession Index
End Sub

Private Sub lblTome_MouseMove(Index As Integer, Button As Integer, Shift As Integer, x As Single, y As Single)
    If LastChoice <> Index Then
        If LastChoice > -1 Then
            lblTome(LastChoice).ForeColor = &HC0C0C0
            lblTome(LastChoice).Refresh
        End If
        LastChoice = Index
        lblTome(Index).ForeColor = RGB(255, 255, 0)
        lblTome(Index).Refresh
    End If
End Sub


