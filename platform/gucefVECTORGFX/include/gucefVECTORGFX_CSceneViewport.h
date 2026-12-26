/*
 *  gucefVECTORGFX: the part of a scene that a view shows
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

#ifndef GUCEF_VECTORGFX_CSCENEVIEWPORT_H
#define GUCEF_VECTORGFX_CSCENEVIEWPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Pan and zoom of a view: between the coordinates of the scene and the pixels of the view. The zoom has fixed steps, so
 *  that meshes made for a step are found again.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneViewport
{
    public:

    static const Float64 MinZoom;
    static const Float64 MaxZoom;

    CSceneViewport( void );

    ~CSceneViewport();

    void SetViewSize( UInt32 width, UInt32 height );

    /** The place of the scene at the left top corner of the view */
    void SetOrigin( Float64 x, Float64 y );

    /** Pixels per unit, limited to MinZoom and MaxZoom */
    void SetZoom( Float64 zoom );

    Float64 GetZoom( void ) const;

    Float64 GetOriginX( void ) const;

    Float64 GetOriginY( void ) const;

    UInt32 GetViewWidth( void ) const;

    UInt32 GetViewHeight( void ) const;

    void ToView( Float64 sceneX, Float64 sceneY, Float64& viewX, Float64& viewY ) const;

    void ToScene( Float64 viewX, Float64 viewY, Float64& sceneX, Float64& sceneY ) const;

    CSceneRect GetVisibleRect( void ) const;

    void PanByPixels( Float64 deltaX, Float64 deltaY );

    /** The place under the pixel stays under it */
    void ZoomAround( Float64 viewX, Float64 viewY, Int32 steps );

    /** Step 0 is a zoom of 1, and StepsPerDoubling steps double it */
    static const Int32 StepsPerDoubling = 4;

    static Float64 GetZoomStep( Int32 step );

    /** The step that is nearest to the zoom */
    static Int32 FindZoomStep( Float64 zoom );

    /** Moves as little as needed to show the rectangle with the margin; its left top part when it is larger than the view. False when nothing moved */
    bool Reveal( const CSceneRect& rect, Float64 marginInPixels );

    void Fit( const CSceneRect& rect, Float64 marginInPixels );

    /** Moves the view so that the place of the scene is at the pixel */
    void KeepInPlace( Float64 sceneX, Float64 sceneY, Float64 viewX, Float64 viewY );

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    Float64 m_originX;
    Float64 m_originY;
    Float64 m_zoom;
    UInt32 m_width;
    UInt32 m_height;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEVIEWPORT_H ? */
