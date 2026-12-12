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

#ifndef GUCEF_VECTORGFX_CSPHERESETTINGSREADER_H
#define GUCEF_VECTORGFX_CSPHERESETTINGSREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#include "gucefVECTORGFX_CFieldReadContext.h"
#define GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#endif /* GUCEF_VECTORGFX_CFIELDREADCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H
#include "gucefVECTORGFX_CSphereColourRamp.h"
#define GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H
#endif /* GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H ? */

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

/** Reads the settings of the shading of a sphere with the parameters: numbers, flags, colours and colour stops; remembers whether all were valid */
class CSphereSettingsReader
{
    public:

    explicit CSphereSettingsReader( const CFieldReadContext& context );

    bool IsOk( void ) const;

    Float64 Number( const CORE::CDataNode* node, const char* name, Float64 fallback );

    bool Flag( const CORE::CDataNode* node, const char* name, bool fallback );

    TSphereColour Colour( const CORE::CDataNode* node, const char* name, const char* fallback );

    TSphereColour Parse( const CORE::CString& text );

    /** Stops: a text "at colour at colour ..." (also from a parameter) or a list of children with 'at' and 'colour' */
    void Stops( const CORE::CDataNode& node, const char* name, CSphereColourRamp& stops );

    private:

    const CFieldReadContext& m_c;
    bool m_ok;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHERESETTINGSREADER_H ? */
