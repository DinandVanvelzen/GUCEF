/*
 *  AssetWorkbenchLib: what a contact sheet lists about the content of a stage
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

#ifndef ASSETWORKBENCHLIB_CSTAGECONTENTINFO_H
#define ASSETWORKBENCHLIB_CSTAGECONTENTINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#include "AssetWorkbenchLib_SMeshStatistics.h"
#define ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#endif /* ASSETWORKBENCHLIB_SMESHSTATISTICS_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a contact sheet lists about what the stage showed: the kind of the asset, its bounds, its statistics and, for a picture, its size */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageContentInfo
{
    public:

    /** An asset of the kind ASSETKIND_OTHER without bounds, statistics or picture size */
    CStageContentInfo( void );

    ASSETCONVERTER::EAssetKind GetKind( void ) const;
    void SetKind( ASSETCONVERTER::EAssetKind kind );

    /** A 3D asset: GetBounds() are its bounds */
    bool HasBounds( void ) const;
    void SetHasBounds( bool hasBounds );

    const GEOMETRY::CTAxisAlignedBox3D< Float32 >& GetBounds( void ) const;
    void SetBounds( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds );

    /** The meshes the statistics are of: 1 for a model, those of the entities of a scene */
    UInt32 GetMeshCount( void ) const;
    void SetMeshCount( UInt32 count );

    /** The sum over those meshes; zero without one */
    const SMeshStatistics& GetStatistics( void ) const;
    void SetStatistics( const SMeshStatistics& statistics );

    /** A texture or picture: its own size */
    UInt32 GetPictureWidth( void ) const;
    UInt32 GetPictureHeight( void ) const;
    void SetPictureSize( UInt32 width, UInt32 height );

    bool operator==( const CStageContentInfo& other ) const;
    bool operator!=( const CStageContentInfo& other ) const;

    private:

    static bool AreEqual( const SMeshStatistics& a, const SMeshStatistics& b );

    private:

    ASSETCONVERTER::EAssetKind m_kind;
    bool m_hasBounds;
    GEOMETRY::CTAxisAlignedBox3D< Float32 > m_bounds;
    UInt32 m_meshCount;
    SMeshStatistics m_statistics;
    UInt32 m_pictureWidth;
    UInt32 m_pictureHeight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGECONTENTINFO_H ? */
