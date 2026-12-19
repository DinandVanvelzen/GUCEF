/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMVAR_H
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMVAR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#include "assetpluginUSD_CUsdPrim.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H
#include "assetpluginUSD_CUsdAttributeReader.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDATTRIBUTEREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A primvar of a geometry prim (or an attribute that is stored like one, such as the normals of a mesh): the values, the
 *  optional indices and the interpolation, with the lookup of the element that a corner of a face uses.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdPrimvar
{
    public:

    enum EInterpolation
    {
        INTERPOLATION_CONSTANT = 0,
        INTERPOLATION_UNIFORM,
        INTERPOLATION_VARYING,
        INTERPOLATION_VERTEX,
        INTERPOLATION_FACEVARYING
    };

    CUsdPrimvar( void );

    /**
     *  Reads the property as authored ("primvars:st", "normals") with its ":indices" property. 'tupleSize' is the
     *  number of numbers of one element. False when the prim has no values for it.
     */
    bool Read( const CUsdPrim& prim, const CORE::CString& property, UInt32 tupleSize, EInterpolation defaultInterpolation );

    bool IsValid( void ) const;

    EInterpolation GetInterpolation( void ) const;

    /** The number of different elements */
    UInt32 GetElementCount( void ) const;

    /** The element a corner of a face uses: 'corner' counts over all corners of all faces; -1 when there is none for it */
    Int64 FindElement( UInt32 corner, UInt32 point, UInt32 face ) const;

    Float64 GetNumber( UInt32 element, UInt32 component ) const;

    static bool ParseInterpolation( const CORE::CString& text, EInterpolation& out );

    private:

    EInterpolation m_interpolation;
    UInt32 m_tupleSize;
    GUCEF::vector< Float64 > m_values;
    GUCEF::vector< Int64 > m_indices;
    bool m_hasIndices;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMVAR_H ? */
