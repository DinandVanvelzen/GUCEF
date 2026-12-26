/*
 *  gucefVECTORGFX: what a layout arranges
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

#ifndef GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H
#define GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H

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

#ifndef GUCEF_VECTORGFX_ESCENETYPES_H
#include "gucefVECTORGFX_ESceneTypes.h"
#define GUCEF_VECTORGFX_ESCENETYPES_H
#endif /* GUCEF_VECTORGFX_ESCENETYPES_H ? */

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

/** what a layout arranges */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardLayoutRequest
{
    public:

    CBoardLayoutRequest( void );

    TBoardLayoutKind GetKind( void ) const { return m_kind; }
    void SetKind( TBoardLayoutKind value ) { m_kind = value; }

    TBoardLayoutDirection GetDirection( void ) const { return m_direction; }
    void SetDirection( TBoardLayoutDirection value ) { m_direction = value; }

    /** Empty for all nodes */
    const GUCEF::set< UInt64 >& GetElementIds( void ) const { return m_elementIds; }
    GUCEF::set< UInt64 >& GetElementIds( void ) { return m_elementIds; }

    Float64 GetLayerGap( void ) const { return m_layerGap; }
    void SetLayerGap( Float64 value ) { m_layerGap = value; }

    Float64 GetNodeGap( void ) const { return m_nodeGap; }
    void SetNodeGap( Float64 value ) { m_nodeGap = value; }

    /** Keeps its place on the screen, 0 for none */
    UInt64 GetAnchorElementId( void ) const { return m_anchorElementId; }
    void SetAnchorElementId( UInt64 value ) { m_anchorElementId = value; }

    /** What is folded takes no space */
    bool HidesFolded( void ) const { return m_hideFolded; }
    void SetHidesFolded( bool value ) { m_hideFolded = value; }

    private:

    TBoardLayoutKind m_kind;
    TBoardLayoutDirection m_direction;
    GUCEF::set< UInt64 > m_elementIds;
    Float64 m_layerGap;
    Float64 m_nodeGap;
    UInt64 m_anchorElementId;
    bool m_hideFolded;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H ? */
