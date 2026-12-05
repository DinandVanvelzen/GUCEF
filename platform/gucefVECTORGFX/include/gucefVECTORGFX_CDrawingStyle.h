/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CDRAWINGSTYLE_H
#define GUCEF_VECTORGFX_CDRAWINGSTYLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H
#include "gucefVECTORGFX_SDrawingStyleSettings.h"
#define GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H
#endif /* GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGSTYLEOVERRIDE_H
#include "gucefVECTORGFX_SDrawingStyleOverride.h"
#define GUCEF_VECTORGFX_SDRAWINGSTYLEOVERRIDE_H
#endif /* GUCEF_VECTORGFX_SDRAWINGSTYLEOVERRIDE_H ? */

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
 *  A style of a drawing: the settings it always has, and overrides that apply in order for the parameters that satisfy their condition
 *  (later overrides win). In the DataNode form the settings are those of the node and the overrides are the children of an 'overrides' child, each with a
 *  'when' child (the condition) and its own settings.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingStyle
{
    public:

    CDrawingStyle( void );

    ~CDrawingStyle();

    SDrawingStyleSettings base;

    GUCEF::vector< SDrawingStyleOverride > overrides;

    /** The settings that hold for the parameters: the base with the overrides that apply */
    void Resolve( const CDrawingParameters& parameters, SDrawingStyleSettings& settings ) const;

    bool operator==( const CDrawingStyle& other ) const;

    bool Write( CORE::CDataNode& node ) const;

    bool Read( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGSTYLE_H ? */
