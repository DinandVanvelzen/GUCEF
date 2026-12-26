/*
 *  AssetWorkbenchLib: a model painted with what is to be seen of its surface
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

#ifndef ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#define ASSETWORKBENCHLIB_CSURFACEPAINTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#include "AssetWorkbenchLib_CModelPartImportance.h"
#define ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#endif /* ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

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

/**
 *  Makes a copy of a model that shows a property of its surface as colours of its vertices, on one unlit material: the texel density, the
 *  islands of the texture layout, the texels whose ray missed the source of a bake, and the importance of its parts. The colours are shaded
 *  a little by the normals, so that the shape can be seen, and need neither textures nor a shader of an engine.
 *
 *  - Density: blue has a quarter of the wanted texels per metre or less, green the wanted number, yellow twice, red four times as many or more.
 *  - Islands: a colour per island; triangles belong to one island when they share an edge with the same texture coordinates.
 *  - Missed: red where the rays of a texel found no source; grey where they did; blue without a picture of the bake.
 *  - Importance: blue is 0, green 1, yellow 2.5, red 4. Outside of the part that is picked the colours are dark.
 *
 *  The nodes and skins are those of the model, which has to be as an importer reads it (CSourceModelReader::Import()); of its levels of detail
 *  the finest one is painted.
 *  Everything can run on any thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSurfacePainter
{
    public:

    enum EView
    {
        VIEW_SHADED = 0     ,   /**< as it is, not painted */
        VIEW_DENSITY        ,
        VIEW_ISLANDS        ,
        VIEW_MISSED         ,
        VIEW_IMPORTANCE     ,
        VIEW_COUNT
    };

    /** The texture that counts for a material: its size, and the coordinates it is read with */
    class ASSETWORKBENCHLIB_PUBLIC_CPP CMaterialTexture
    {
        public:

        CMaterialTexture( void );
        CMaterialTexture( UInt32 width, UInt32 height, UInt32 uvSet );

        /** 0 without a texture */
        UInt32 GetWidth( void ) const { return m_width; }
        UInt32 GetHeight( void ) const { return m_height; }
        UInt32 GetUvSet( void ) const { return m_uvSet; }
        /** How often it repeats over the unit square */
        Float32 GetTiling( UInt32 axis ) const { return m_tiling[ axis ]; }
        void SetTiling( Float32 u, Float32 v ) { m_tiling[ 0 ] = u; m_tiling[ 1 ] = v; }
        /** The grey picture of the bake: white where the rays missed; without data when there is none */
        const IMAGE::TPixelMapPtr& GetMissed( void ) const { return m_missed; }
        void SetMissed( const IMAGE::TPixelMapPtr& value ) { m_missed = value; }

        private:

        UInt32 m_width;
        UInt32 m_height;
        UInt32 m_uvSet;
        Float32 m_tiling[ 2 ];
        IMAGE::TPixelMapPtr m_missed;
    };
    typedef GUCEF::vector< CMaterialTexture > TMaterialTextureVector;

    class ASSETWORKBENCHLIB_PUBLIC_CPP CInput
    {
        public:

        CInput( void );

        TMaterialTextureVector textures;        /**< per material of the scene; a material without one has no density */
        Float32 wantedDensity;                  /**< texels per metre; 0 takes the median of the model */
        CModelPartImportance::TPartVector parts;
        bool hasPickedPart;                     /**< whether 'pickedPart' is shown bright and the rest dark */
        CModelPartImportance::CPart pickedPart;
        bool isLinear;                          /**< whether the engine takes the colours as linear light, else they go to the screen as they are */

    };

    /** What was found while painting */
    class ASSETWORKBENCHLIB_PUBLIC_CPP CFacts
    {
        public:

        CFacts( void );

        UInt32 triangles;
        Float32 medianDensity;                  /**< texels per metre, by area; 0 when no material has a texture */
        Float32 lowDensity;                     /**< a twentieth of the area has less */
        Float32 highDensity;                    /**< a twentieth of the area has more */
        Float32 usedDensity;                    /**< the one that is green */
        UInt32 islands;
        Float32 missedPart;                     /**< of the area with a picture of the bake; -1 without one */
        Float32 leastImportance;
        Float32 mostImportance;
    };

    static const UInt32 MaxPaintedTriangles = 400000;   /**< the triangles that the texels of a picture are painted on at most */

    static const char* GetViewName( EView view );
    static bool StringToView( const CORE::CString& text, EView& view );

    /** Paints; false with the reason when the scene has nothing that can be painted so */
    static bool Paint( const ASSETCONVERTER::CAssetScene& scene, EView view, const CInput& input, ASSETCONVERTER::CAssetScene& painted, CFacts& facts, CORE::CString& problem );

    /** The texel densities of the model without painting it: the density facts */
    static void MeasureDensity( const ASSETCONVERTER::CAssetScene& scene, const TMaterialTextureVector& textures, CFacts& facts );

    /** The size of the textures of the materials that the meshes use, read from the pictures; what cannot be read has no size */
    static void ReadTextures( const ASSETCONVERTER::CAssetScene& scene, TMaterialTextureVector& textures );

    /** The islands of a submesh: per triangle the number of its island, from 0. The number of islands */
    static UInt32 FindIslands( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 uvSet, GUCEF::vector< UInt32 >& islandOfTriangle );

    /** The colours of the scales, as they are seen on the screen, 0 to 1 */
    static void GetDensityColour( Float32 density, Float32 wantedDensity, Float32 colour[ 3 ] );
    static void GetImportanceColour( Float32 importance, Float32 colour[ 3 ] );

    private:

    CSurfacePainter( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSURFACEPAINTER_H ? */
