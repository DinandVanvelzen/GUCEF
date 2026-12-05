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

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H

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
 *  The named values a drawing is rendered with: the colour of a plate, the caption, the state of a button. Everything is text;
 *  a number or a colour is read from the text where it is used. A drawing carries default values, the caller overrides some.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingParameters
{
    public:

    typedef GUCEF::map< CORE::CString, CORE::CString >  TParameterMap;

    CDrawingParameters( void );

    ~CDrawingParameters();

    void Clear( void );

    void Set( const CORE::CString& name, const CORE::CString& value );

    /** A number, written with at most six decimals */
    void SetNumber( const CORE::CString& name, Float64 value );

    bool Has( const CORE::CString& name ) const;

    /** Gives the value of the parameter; false when there is none */
    bool Get( const CORE::CString& name, CORE::CString& value ) const;

    UInt32 GetCount( void ) const;

    const TParameterMap& GetMap( void ) const;

    /** Takes all values of 'other' over this one's: what both have becomes the value of 'other' */
    void Merge( const CDrawingParameters& other );

    bool operator==( const CDrawingParameters& other ) const;

    /** Writes every parameter as an attribute of the node */
    bool Write( CORE::CDataNode& node ) const;

    /** Reads every attribute of the node as a parameter, added to the ones there are */
    bool Read( const CORE::CDataNode& node );

    private:

    TParameterMap m_values;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */
