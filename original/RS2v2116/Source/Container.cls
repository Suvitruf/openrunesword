VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
END
Attribute VB_Name = "Container"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = False
Option Explicit

' The Container that is open
Private myItem As Item
' Index to first Item showing inside Container
Private myTopIndex As Integer
' The index to the picContainer() that represents this Container
Private myIndex As Integer

Public Property Get Index() As Integer
    Index = myIndex
End Property

Public Property Let Index(NewValue As Integer)
    myIndex = NewValue
End Property

Public Property Get ItemX() As Item
    Set ItemX = myItem
End Property

Public Property Set ItemX(NewValue As Item)
    Set myItem = NewValue
End Property

Public Property Get TopIndex() As Integer
    TopIndex = myTopIndex
End Property

Public Property Let TopIndex(NewValue As Integer)
    myTopIndex = NewValue
End Property



