VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
END
Attribute VB_Name = "DialogStack"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = False
Option Explicit

' Unique index for this Factoid
Private myIndex As Integer
' Things said by Creature
Private myText As String
' Creature talking
Private myCreature As Creature

Public Property Get Index() As Integer
    Index = myIndex
End Property

Public Property Let Index(NewIndex As Integer)
    myIndex = NewIndex
End Property

Public Property Get Text() As String
    Text = Trim(myText)
End Property

Public Property Let Text(NewText As String)
    myText = Trim(NewText)
End Property

Public Property Get CreatureTalking() As Creature
    Set CreatureTalking = myCreature
End Property

Public Property Set CreatureTalking(CreatureX As Creature)
    Set myCreature = CreatureX
End Property
