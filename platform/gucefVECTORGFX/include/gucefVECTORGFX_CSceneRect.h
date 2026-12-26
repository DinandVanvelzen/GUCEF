/*
 *  gucefVECTORGFX: a rectangle of a scene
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

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#define GUCEF_VECTORGFX_CSCENERECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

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

/** A rectangle in the coordinates of a scene, Float64, with its left top corner and its size. */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneRect
{
    public:

    CSceneRect( void );

    Float64 GetX( void ) const { return m_x; }
    void SetX( Float64 value ) { m_x = value; }

    Float64 GetY( void ) const { return m_y; }
    void SetY( Float64 value ) { m_y = value; }

    Float64 GetWidth( void ) const { return m_width; }
    void SetWidth( Float64 value ) { m_width = value; }

    Float64 GetHeight( void ) const { return m_height; }
    void SetHeight( Float64 value ) { m_height = value; }

    static CSceneRect Make( Float64 x, Float64 y, Float64 width, Float64 height );

    bool Contains( Float64 pointX, Float64 pointY ) const;

    bool Contains( const CSceneRect& other ) const;

    bool Intersects( const CSceneRect& other ) const;

    /** Grows to hold the other one */
    void Include( const CSceneRect& other );

    private:

    Float64 m_x;
    Float64 m_y;
    Float64 m_width;
    Float64 m_height;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CSceneRect > TSceneRectVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */
