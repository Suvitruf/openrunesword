VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
END
Attribute VB_Name = "EntrySketch"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = False
Option Explicit

Dim myIndex As Integer

Dim myAreaIndex As Integer
Dim myMapIndex As Integer
Dim myEntryIndex As Integer

Dim myAreaName As String
Dim myMapName As String
Dim myEntryName As String

Public Property Get Index() As Integer
    Index = myIndex
End Property

Public Property Let Index(NewValue As Integer)
    myIndex = NewValue
End Property

Public Property Get AreaIndex() As Integer
    AreaIndex = myAreaIndex
End Property

Public Property Let AreaIndex(NewValue As Integer)
    myAreaIndex = NewValue
End Property

Public Property Get MapIndex() As Integer
    MapIndex = myMapIndex
End Property

Public Property Let MapIndex(NewValue As Integer)
    myMapIndex = NewValue
End Property

Public Property Get EntryIndex() As Integer
    EntryIndex = myEntryIndex
End Property

Public Property Let EntryIndex(NewValue As Integer)
    myEntryIndex = NewValue
End Property

Public Property Get AreaName() As String
    AreaName = myAreaName
End Property

Public Property Let AreaName(NewValue As String)
    myAreaName = NewValue
End Property

Public Property Get MapName() As String
    MapName = myMapName
End Property

Public Property Let MapName(NewValue As String)
    myMapName = NewValue
End Property

Public Property Get EntryName() As String
    EntryName = myEntryName
End Property

Public Property Let EntryName(NewValue As String)
    myEntryName = NewValue
End Property
