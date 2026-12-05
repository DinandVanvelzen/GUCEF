/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_GUI_CICAROUSELMODEL_H
#define GUCEF_GUI_CICAROUSELMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWidget;
class CGUIContext;

/**
 *  The slides a CCarousel shows: how many there are, and the widget of a slide on demand. The application implements it on
 *  its own content (news cards, hero art, screenshots, tips, characters to pick); the carousel knows nothing of what a
 *  slide is.
 *
 *  A slide is any widget, or the root widget of a form: the model makes it with CreateSlideWidget() in the context of the
 *  carousel when the carousel needs it, and gets it back with ReleaseSlideWidget() when the carousel is done with it. The
 *  carousel puts the widget below itself, sizes it to the slide and shows it only while it is on screen; it does not touch
 *  anything else of the widget.
 *
 *  A slide is light or heavy (IsSlideHeavy()). The carousel makes a light slide ahead of time, so it is there when the slide
 *  next to the one shown slides in, and keeps it while it is the shown slide or next to it. A heavy slide (a movie, a web
 *  page, a 3D scene) is made when the carousel starts to show it, and released as soon as it is not on screen any more. Only
 *  the slides on screen are updated, whatever kind they are.
 *
 *  The model tells that the slides changed (a different count, other content) with SlidesChangedEvent, which it raises on
 *  the thread the GUI runs on; the carousel then releases the widgets it holds and asks again for what it needs.
 */
class GUCEF_GUI_PUBLIC_CPP CICarouselModel : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent SlidesChangedEvent;       /**< no data: the number of slides or what they show changed */

    static void RegisterEvents( void );

    CICarouselModel( void );

    virtual ~CICarouselModel() GUCEF_VIRTUAL_OVERRIDE;

    /** How many slides there are */
    virtual UInt32 GetSlideCount( void ) const = 0;

    /**
     *  Makes the widget of slide 'index' in 'context' (CGUIContext::CreateWidget() with no parent, and what goes below it).
     *  NULL when the slide cannot be made now; the carousel shows an empty slide and asks again when it needs the slide next
     */
    virtual CWidget* CreateSlideWidget( UInt32 index, CGUIContext& context ) = 0;

    /**
     *  The carousel is done with the widget CreateSlideWidget() made for slide 'index'. The default destroys it with
     *  CGUIContext::DestroyWidget(); a model that keeps its slides (to reuse them) overrides it
     */
    virtual void ReleaseSlideWidget( UInt32 index, CWidget* widget );

    /** Whether the slide is expensive to keep: made when it is about to show, released when it is not on screen. The default is no */
    virtual bool IsSlideHeavy( UInt32 index ) const;

    /** The name of the slide for those who cannot see it: the tooltip of its dot and what a screen reader says. The default is empty */
    virtual CString GetSlideTitle( UInt32 index ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CICarouselModel( const CICarouselModel& src );
    CICarouselModel& operator=( const CICarouselModel& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CICAROUSELMODEL_H ? */
