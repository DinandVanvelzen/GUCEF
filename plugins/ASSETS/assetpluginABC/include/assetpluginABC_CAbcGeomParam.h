/*
 *  assetpluginABC: CAbcGeomParam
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCGEOMPARAM_H
#define GUCEF_ASSETPLUGIN_ABC_CABCGEOMPARAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#include "assetpluginABC_CAbcCompound.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#include "assetpluginABC_CAbcTimeSampling.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCTIMESAMPLING_H ? */

#ifndef ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#include "AssetConverterLib_CPolygonMeshBuilder.h"
#define ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#endif /* ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A geometry parameter of a shape: normals, texture coordinates, colours and the like. It is one array property, or, when the
 *  values are indexed, a compound property with the array ".vals" and the array ".indices". Its meta data names the scope of
 *  the values: "con" (one for the shape), "uni" (one per face), "var" and "vtx" (one per point) or "fvr" (one per corner of
 *  a face). The values stay in the compound it was opened from, which must outlive the parameter.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcGeomParam
{
    public:

    enum EScope
    {
        SCOPE_UNKNOWN = 0,
        SCOPE_CONSTANT   ,
        SCOPE_UNIFORM    ,
        SCOPE_VARYING    ,
        SCOPE_VERTEX     ,
        SCOPE_FACEVARYING
    };

    CAbcGeomParam( void );

    ~CAbcGeomParam();

    /** Opens the parameter of the name below the compound; false when there is none or its layout is not one of a parameter */
    bool Open( const CAbcCompound& parent, const char* name );

    bool IsOpen( void ) const;

    bool IsIndexed( void ) const;

    EScope GetScope( void ) const;

    /** The number of numbers per value (3 for a vector) */
    UInt32 GetExtent( void ) const;

    UInt64 GetSampleCount( void ) const;

    /** Whether the values (and the indices) are the same in every sample */
    bool IsConstant( void ) const;

    const CAbcTimeSampling& GetTimeSampling( void ) const;

    /** The numbers of a sample and its indices (empty for values that are not indexed); a sample past the last one reads the last */
    bool ReadSample( UInt64 sample, GUCEF::vector< Float64 >& values, GUCEF::vector< UInt32 >& indices ) const;

    /**
     *  The sample as an attribute of the polygon mesh builder. The scope of the values is the one of the meta data; when that is
     *  missing it is told from the number of values: one is constant, as many as points per point, as many as faces per
     *  face, else per corner. 'flipSecondComponent' turns v into 1 - v, for texture coordinates.
     */
    bool ReadAttribute( UInt64 sample, UInt32 pointCount, UInt32 faceCount, UInt32 cornerCount, bool flipSecondComponent, ASSETCONVERTER::CPolygonMeshBuilder::CAttribute& attribute ) const;

    private:

    CAbcGeomParam( const CAbcGeomParam& src );
    CAbcGeomParam& operator=( const CAbcGeomParam& src );

    const CAbcCompound* m_parent;
    Int32 m_index;
    CAbcCompound m_inner;
    const CAbcCompound* m_valuesOwner;
    Int32 m_valuesIndex;
    Int32 m_indicesIndex;
    EScope m_scope;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCGEOMPARAM_H ? */
