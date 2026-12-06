/*-------------------------------------------------------------------------
 |
 |  File Name   :  IconButton.cpp
 |
 |  Description :
 |
 |   This module  contains the  class 'IconButton' which  implements push
 |   button widget which contains and shows two different icons depending
 |   on the 'checked' state of the button.
 |
 |
 |  Developer : Oskar Leirich                Creation date : 16.Jul.2023
 |  Modified  : Oskar Leirich                Last changes  : 09.Nov.2026
 |
 |
 |  This unit contains following member functions :
 |   of IconButton :
 |    IconButton                ~IconButton               getText
 |    hitButton                 minimumSizeHint           paintEvent
 |    set                       setIcon                   setText
 |    sizeHint
 |
 +-------------------------------------------------------------------------*/

#include "IconButton.h"

/*------------------------------------------*/
/*   C O N S T -  D e c l a r a t i o n s   */
/*------------------------------------------*/

const int cIconSize = 24;

/*-------------------------------------------------------------------------
 |
 |  C O N S T R U C T O R  of  IconButton
 |
 |  Description :
 |
 |   The constructor initializes some variables.
 |
 |  Input parameters :
 |   parent          : parent widget
 |
 +-------------------------------------------------------------------------*/

IconButton::IconButton ( QWidget * parent ) : QPushButton (parent)
{
  QString style;

  toggleAlways = false;

  setStyleSheet ( "QPushButton {background-color:  #eee9e9}" );

  btnState = false;
  btnIcon  = nullptr;

  align    = "left";
  margin   = 4;    // icon margin to button
  sizeH    = 22;
  sizeW    = 22;

  setCheckable (true);

}               /*-----  IconButton  -----*/


/*-------------------------------------------------------------------------
 |
 |   D E S T R U C T O R  of  IconButton
 |
 |  Description :
 |
 |   The destructor is empty and just placeholder for the future.
 |
 +-------------------------------------------------------------------------*/

IconButton::~IconButton ()
{


}               /*-----  ~IconButton  -----*/


/*-------------------------------------------------------------------------
 |
 |  Member function :  hitButton  of  IconButton
 |
 |  Description :
 |
 |   This function returns true if the given point position is inside the
 |   clickable button rectangle; otherwise  returns false.  The clickable
 |   area is the entire widget. An  additional check is done if the point
 |   is within  the icon, in this  case the signal 'iconToggled'  is sent
 |   with the index of this button.
 |
 +-------------------------------------------------------------------------*/

bool IconButton::hitButton ( const QPoint & pos ) const
{
  QPoint    hit;
  QPoint    pnt;
  QRect     rect;
  int       index;
  bool      ok;

  // no dynamic cast required because of using this pointer
  if ( not GraphicUtils::containsPoint ( (QWidget *) this, pos ) )
    return false;

  ok   = false;

  hit  = mapToGlobal (pos);
  pnt  = mapToGlobal ( this->pos () );

  rect = this->rect ();
  rect.translate (pnt);

  if ( ( hit.x () < ( pnt.x () + cIconSize ) )and
       ( hit.y () < ( pnt.y () + cIconSize ) ) )
  {
    index = property ( "Index" ).toInt ();
    emit iconToggled (index);

    if (toggleAlways)
      ok = QPushButton::hitButton (pos);
  }
  else
    ok = QPushButton::hitButton (pos);

  return ok;

}               /*-----  hitButton  -----*/


/*-------------------------------------------------------------------------
 |
 |  Member function :  minimumSizeHint  of  IconButton
 |
 |  Description :
 |
 |   This function returns the recommended minimum size for the widget.
 |
 +-------------------------------------------------------------------------*/

QSize IconButton::minimumSizeHint () const
{

  return QSize ( sizeW, sizeH );

}               /*-----  minimumSizeHint  -----*/


/*-------------------------------------------------------------------------
 |
 |  Member function :  paintEvent  of  IconButton
 |
 |  Description :
 |
 |   This function is the event handler for painting widget. It draws the
 |   icon and the text.
 |
 |  Input parameter  :
 |   event           : paint event
 |
 +-------------------------------------------------------------------------*/

void IconButton::paintEvent ( QPaintEvent * event )
{
  QPainter  painter;
  int       w, h;
  int       wm, hm;

  QPushButton::paintEvent (event);

  h = height ();
  w = width  ();

  hm = h - 2 * margin;
  wm = w - 2 * margin;

  painter.begin (this);

  if ( align == "left" )
  {
    btnIcon->paint ( & painter, QRect ( margin, margin, hm, hm ) );

    painter.drawText ( QRect ( hm, 0, w - h, h ), Qt::AlignCenter, btnName );
  }

  if ( align == "right" )
  {
    btnIcon->paint ( & painter, QRect ( wm - h, margin, hm, hm ) );

    painter.drawText ( QRect ( margin, 0, w - h, h ), Qt::AlignCenter, btnName );
  }

  painter.end ();

}               /*-----  paintEvent  -----*/


/*-------------------------------------------------------------------------
 |
 |  Member function :  text  of  IconButton
 |
 |  Description :
 |
 |   This function returns the text for this button.
 |
 |  Output parameter  :
 |   QString          : text of the led
 |
 +-------------------------------------------------------------------------*/

QString IconButton::text () const
{

  return btnName;

}               /*-----  text  -----*/


/*-------------------------------------------------------------------------
 |
 |  Member function :  setText  of  IconButton
 |
 |  Description :
 |
 |   This function sets the new text for this button.
 |
 |  Input parameter  :
 |   text           : new text
 |
 +-------------------------------------------------------------------------*/

void IconButton::setText ( const QString & text )
{

  btnName = text;

  QPushButton::setText ( "" );

}               /*-----  setText  -----*/


/*-------------------------------------------------------------------------
 |
 |  Member function :  setIcon  of  IconButton
 |
 |  Description :
 |
 |   This function sets the new icon for this button.
 |
 |  Input parameter  :
 |   icon           : new icon
 |
 +-------------------------------------------------------------------------*/

void IconButton::setIcon ( const QIcon & icon )
{

  btnIcon = (QIcon *) & icon;

}               /*-----  setIcon  -----*/


/*-------------------------------------------------------------------------
 |
 |  Member function :  sizeHint  of  IconButton
 |
 |  Description :
 |
 |   This function returns the minimum size for the widget.
 |
 +-------------------------------------------------------------------------*/

QSize IconButton::sizeHint () const
{

  return QSize ( sizeW, sizeH );

}               /*-----  sizeHint  -----*/


/*-------------------------------------------------------------------------
 |
 |  Member function :  set  of  IconButton
 |
 |  Description :
 |
 |   This function is  a generic setter which sets the  given property to
 |   the given value.
 |
 +-------------------------------------------------------------------------*/

void IconButton::set ( QString prop, QString value )
{
  L_String parts;

  if ( prop == "iconSize" )
  {
    if ( not value.contains ( "," ) )
      return;

    parts = value.split ( "," );

    sizeW = parts [0].toInt ();
    sizeH = parts [1].toInt ();
  }

  if ( prop == "align" )
    align = value;

  if ( prop == "margin" )
    margin = value.toInt ();

}               /*-----  set  -----*/

