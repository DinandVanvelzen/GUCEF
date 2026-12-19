/*
 *  assetpluginABC: CAbcMeshReader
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H
#define GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H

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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCGEOMPARAM_H
#include "assetpluginABC_CAbcGeomParam.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCGEOMPARAM_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCGEOMPARAM_H ? */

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
 *  The geometry of a PolyMesh or SubD object: the positions of the points, the faces as a count of corners per face and the
 *  point of every corner, and the parameters of the shape (normals, texture coordinates, colours). The faces of Alembic wind
 *  clockwise, which the reader tells the mesh builder. Parameters that are not normals, texture coordinates or colours are
 *  listed by GetUnusedParameters().
 *
 *  Samples are read by index. A mesh whose faces are the same in every sample is a mesh with a constant topology, whose
 *  samples differ in positions only.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcMeshReader
{
    public:

    CAbcMeshReader( void );

    ~CAbcMeshReader();

    /** Opens the shape of the object; 'isSubD' says which of the two schemas it is */
    bool Open( const CAbcArchive& archive, UInt32 object, bool isSubD, CORE::CString& error );

    UInt64 GetSampleCount( void ) const;

    const CAbcTimeSampling& GetTimeSampling( void ) const;

    bool IsTopologyConstant( void ) const;

    bool ArePositionsConstant( void ) const;

    bool ReadPositions( UInt64 sample, GUCEF::vector< Float32 >& positions ) const;

    bool ReadTopology( UInt64 sample, GUCEF::vector< UInt32 >& faceCounts, GUCEF::vector< UInt32 >& cornerPoints ) const;

    /** Gives the builder the positions, the faces and every parameter of the sample */
    bool Prepare( UInt64 sample, ASSETCONVERTER::CPolygonMeshBuilder& builder ) const;

    /** The scheme of a SubD ("catmull-clark", "loop", "bilinear"); empty for a PolyMesh */
    CORE::CString GetSubdivisionScheme( void ) const;

    /** Whether the SubD has creases or corners that the cage does not carry */
    bool HasCreases( void ) const;

    /** Whether the SubD has holes: faces that are no part of the limit surface */
    bool HasHoles( void ) const;

    /** The names of the parameters of the shape that are not read */
    const CORE::CString::StringVector& GetUnusedParameters( void ) const;

    private:

    CAbcMeshReader( const CAbcMeshReader& src );
    CAbcMeshReader& operator=( const CAbcMeshReader& src );

    void Clear( void );

    CAbcCompound m_properties;
    CAbcCompound m_geom;
    CAbcCompound m_arbitrary;
    Int32 m_positionsIndex;
    Int32 m_cornersIndex;
    Int32 m_countsIndex;
    bool m_isSubD;
    CAbcGeomParam m_normals;
    GUCEF::vector< CAbcGeomParam* > m_uvSets;
    CAbcGeomParam m_colours;
    CORE::CString::StringVector m_unusedParameters;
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

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCMESHREADER_H ? */
