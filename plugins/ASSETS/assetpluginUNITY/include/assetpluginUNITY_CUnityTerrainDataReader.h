/*
 *  assetpluginUNITY: the reader of a TerrainData asset of Unity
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATAREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATAREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#include "assetpluginUNITY_CUnityYamlFile.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H
#include "assetpluginUNITY_CUnityTerrainData.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the TerrainData object (class 156) of a Unity file, binary or text, in the layouts of the versions of the
 *  editor. Members are read by name and used when they are there, never selected by a version number:
 *
 *  - the heights are m_Heightmap.m_Resolution squared, or m_Width and m_Height (before 2019.3), 16 bit values of
 *    0..32766 in rows along z; m_Scale holds the metres between two heights and the height of the full range;
 *  - the layers are the TerrainLayer assets of m_SplatDatabase.m_TerrainLayers, or the SplatPrototype entries of
 *    m_Splats (before 2018.3); layer i is channel i % 4 of the alpha texture i / 4, a Texture2D object of the same file;
 *  - the density of the painted details is assembled from m_DetailDatabase.m_Patches;
 *  - the trees and their prototypes are read as they are.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityTerrainDataReader
{
    public:

    /**
     *  Reads the TerrainData object 'fileId' of 'file' and the splat Texture2D objects it names in the same file. Notes
     *  (unknown texture formats, unknown fields kept, layers without alpha texture) go in 'notes'; false with 'problem'
     *  when the heights or the sizes cannot be read
     */
    static bool Read( const CUnityYamlFile& file, Int64 fileId, CUnityTerrainData& out, CORE::CString::StringVector& notes, CORE::CString& problem );

    /** The RGBA8 pixels of mip 0 of a Texture2D document (formats RGBA32 4, ARGB32 5, BGRA32 14, RGB24 3, Alpha8 1, R8 63; others: false) */
    static bool ReadTexturePixels( const CORE::CDataNode& textureBody, UInt32& width, UInt32& height, GUCEF::vector< UInt8 >& rgba, CORE::CString& problem );

    /**
     *  Assembles the per prototype density maps from the patches: patch k is at column k % patchCount and row k /
     *  patchCount, the cell c of a block at column c % samples and row c / samples of the patch, the block b of a patch
     *  holds the cells of the prototype layerIndices[ b ]. 'density' gets 'prototypeCount' maps of resolution squared,
     *  an empty one for a prototype that no patch paints
     */
    static bool AssembleDetailDensity( const CORE::CDataNode& detailDatabase, UInt32 prototypeCount, UInt32& resolution,
                                       GUCEF::vector< GUCEF::vector< UInt8 > >& density, CORE::CString& problem );

    /** Bilinear resample of a corner-aligned square picture of 'from' texels per side to 'to' texels per side */
    static void ResampleCornerAligned( const UInt8* source, UInt32 from, UInt32 to, GUCEF::vector< UInt8 >& out );

    private:

    CUnityTerrainDataReader( void );
    ~CUnityTerrainDataReader();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATAREADER_H ? */
