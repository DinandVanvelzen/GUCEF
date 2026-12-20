/*
 *  assetcookerOGRENEXT: the array textures and the values of the decals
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_ETYPES_H
#include "gucefIMAGE_ETypes.h"
#define GUCEF_IMAGE_ETYPES_H
#endif /* GUCEF_IMAGE_ETYPES_H ? */

#ifndef GUCEF_MATH_CTMATRIX3D_H
#include "gucefMATH_CTMatrix3D.h"
#define GUCEF_MATH_CTMATRIX3D_H
#endif /* GUCEF_MATH_CTMATRIX3D_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDECAL_H
#include "AssetConverterLib_CAssetDecal.h"
#define ASSETCONVERTERLIB_CASSETDECAL_H
#endif /* ASSETCONVERTERLIB_CASSETDECAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#include "assetcookerOGRECOMMON_CDataObjectCookContext.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H
#include "assetcookerOGRENEXT_CDecalGraph.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the textures and the values that the decals of OgreNext need from the decals of an asset.
 *
 *  OgreNext draws the decals of a scene from three array textures: base colour with the opacity, normals and emission. Every decal
 *  has a slice in each of them. The arrays are files of the format OITD of OgreNext, which holds arrays and signed formats:
 *
 *  - <stem>.decalcolours.oitd: RGBA8, sRGB, the alpha is that of the material times the opacity of the decal
 *  - <stem>.decalnormals.oitd: RG8 with a sign, x and y of the normal with green up
 *  - <stem>.decalemission.oitd: linear light, RGBA16F or R11G11B10F when the profile has it
 *
 *  An array that no decal needs is not written. Decals that look the same share a slice. Every slice has the same size, a power of
 *  two: that of the largest picture and its repetitions, at most MaxSliceSize and the texture size of the profile. The rectangle
 *  of the texture that the decal shows is resampled into the slice, so the coordinates of the decal run from 0 to 1.
 *
 *  The shader weighs the normal and the emission with the alpha of the base colour. A decal that changes no base colour, roughness or metalness has
 *  the alpha 0 there and its own opacity in the normal and the emission; IgnoresAlphaDiffuse() says so.
 *
 *  A material with a graph (the extension GUCEF_material_graph) that CDecalGraph can run has the values of its graph in the slices, and its mean roughness
 *  and metalness. A graph that depends on the place of the decal is run for each node that shows the decal, which has slices of its own then. What the graph
 *  has no output for is not changed. A graph that cannot be run is reported, and the plain values of the material are used.
 *
 *  The order, the fades, what a decal changes and whether it multiplies are for COgreNextDecals of pluginglueOGRENEXT, which the scene extras tell.
 *  The stock HLMS has none of it: there a decal that multiplies, or that changes the roughness without the colour, shows its colour. What the
 *  runtime does not have either is reported as an approximation.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CDecalArrayCook
{
    public:

    enum ELimits
    {
        MaxSliceSize = 1024     ,   /**< the largest side of a slice */
        MaxSliceCount = 2048    ,   /**< the slices that array textures have at least on the render systems */
        OrderCount = 5              /**< the render queues of decals: 0 is drawn first */
    };

    enum EArray
    {
        ARRAY_COLOUR = 0    ,
        ARRAY_NORMAL        ,
        ARRAY_EMISSION      ,
        ARRAY_COUNT
    };

    typedef OGRECOMMON::CDataObjectCookContext::TFileCallback TFileCallback;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** What a decal of OgreNext gets */
    class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CPlacement
    {
        public:

        CPlacement( void );

        bool IsPlaced( void ) const;

        UInt32 GetSlice( EArray kind ) const;

        /** The render queue, 0 to OrderCount - 1 */
        UInt32 GetOrder( void ) const;

        Float32 GetRoughness( void ) const;

        Float32 GetMetalness( void ) const;

        bool IgnoresAlphaDiffuse( void ) const;

        /** What of the surface the decal changes: bits of ASSETCONVERTER::CAssetDecal::EAffects */
        UInt32 GetChanges( void ) const;

        /** Whether the decal multiplies the colour of the surface */
        bool Multiplies( void ) const;

        private:

        friend class CDecalArrayCook;

        bool m_isPlaced;
        UInt32 m_slices[ ARRAY_COUNT ];
        UInt32 m_order;
        Float32 m_roughness;
        Float32 m_metalness;
        bool m_ignoresAlphaDiffuse;
        UInt32 m_changes;
        bool m_multiplies;
    };

    /** The objects must outlive the cook */
    CDecalArrayCook( const ASSETCONVERTER::CAssetScene& scene    ,
                     OGRECOMMON::COutputNames& names             ,
                     const ASSETCONVERTER::CCookProfile& profile ,
                     ASSETCONVERTER::CConversionReport& report   );

    ~CDecalArrayCook();

    /** Makes the arrays of the decals that a node of the scene has. False, reported, when a file cannot be made; no decal is placed then */
    bool Cook( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CORE::CString& stem, TFileCallback addFile, void* context );

    /** What the decal of a node of the scene gets, NULL for one that is not placed */
    const CPlacement* GetPlacement( size_t decal, UInt32 node ) const;

    /** The resource name of an array, empty when no decal needs it */
    const CORE::CString& GetFile( EArray kind ) const;

    /** The names of the arrays that were written */
    void GetFiles( CORE::CString::StringVector& files ) const;

    private:

    typedef GUCEF::vector< Float32 > TFloatVector;

    /** A picture in linear light, RGBA */
    class SPicture
    {
        public:

        SPicture( void );

        UInt32 width;
        UInt32 height;
        IMAGE::TWrapMode wrap[ 2 ];
        TFloatVector texels;
    };
    typedef GUCEF::map< CORE::CString, SPicture > TPictureMap;

    /** What a slice shows: two decals with the same values share it */
    class SSlice
    {
        public:

        SSlice( void );

        bool operator==( const SSlice& other ) const;

        Int32 material;             /**< -1 for the slice of the decals that do not have the kind */
        Int32 graph;                /**< index in the graphs; -1 for the plain values of the material */
        bool isWeighted;            /**< the normal and the emission: with the opacity in them */
        Float32 opacity;
        Float32 uvScale[ 2 ];
        Float32 uvOffset[ 2 ];
    };
    typedef GUCEF::vector< SSlice > TSliceVector;

    /** A texture that a slice is made of, with the way from the coordinates of the slice to those of the texture */
    class SSource
    {
        public:

        SSource( void );

        void Sample( Float32 u, Float32 v, Float32 rgba[ 4 ] ) const;

        const SPicture* picture;    /**< NULL without one */
        IMAGE::TWrapMode wrap[ 2 ];
        MATH::TFloat32Matrix3D transform;
    };

    /** The textures of the graph of a material */
    class CGraphSampler : public CDecalGraph::TSampler
    {
        public:

        CGraphSampler( void );

        virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE;

        virtual bool GetSize( const CORE::CString& texture, UInt32 size[ 3 ] ) GUCEF_VIRTUAL_OVERRIDE;

        GUCEF::map< CORE::CString, SSource > sources;
    };

    /** The graph of a decal with its textures */
    class CGraphOfDecal
    {
        public:

        CGraphOfDecal( void );

        CGraphSampler sampler;
        CDecalGraph graph;
        Int32 material;
        Float32 uvScale[ 2 ];
        Float32 uvOffset[ 2 ];

        private:

        CGraphOfDecal( const CGraphOfDecal& src );              /**< not implemented */
        CGraphOfDecal& operator=( const CGraphOfDecal& src );   /**< not implemented */
    };
    typedef GUCEF::vector< CGraphOfDecal* > TGraphVector;

    /** The index of the graph that the decal shows at a node; -1, reported, when its material has none that can be run. The other nodes of a decal are
     *  not reported again */
    Int32 AddGraph( UInt32 node, const ASSETCONVERTER::CAssetDecal& source, const CORE::CString& subject, bool isFirstNode );

    void DeleteGraphs( void );

    const SPicture* GetPicture( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour );

    bool GetSource( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour, const SSlice& slice, SSource& source );

    /** The texture that gives the kind its values */
    static const ASSETCONVERTER::CAssetTextureReference& GetReference( const ASSETCONVERTER::CAssetMaterial& material, EArray kind );

    UInt32 AddSlice( EArray kind, const SSlice& slice );

    /** An array has as many slices as it can have */
    bool IsFull( void ) const;

    UInt32 GetSliceSize( EArray kind );

    /** One point of the slice, with the alpha that the kinds are weighed with in the last value */
    void Evaluate( EArray kind, const SSlice& slice, const SSource& main, const SSource& opacity, Float32 u, Float32 v, Float32 rgba[ 4 ] ) const;

    void MakeSlice( EArray kind, const SSlice& slice, UInt32 size, TFloatVector& texels );

    /** Half the size: the colours of a base colour count by their opacity */
    static void MakeLevel( EArray kind, const TFloatVector& texels, UInt32 size, TFloatVector& level );

    static void AddWeighted( EArray kind, const Float32 rgba[ 4 ], Float32 sum[ 4 ], Float32 plain[ 3 ] );

    static void FinishWeighted( EArray kind, Float32 count, const Float32 sum[ 4 ], const Float32 plain[ 3 ], Float32 rgba[ 4 ] );

    bool WriteArray( EArray kind, const CORE::CString& stem, TFileCallback addFile, void* context );

    /** False for a decal that every other node shows as this one does */
    bool Place( UInt32 node, const ASSETCONVERTER::CAssetDecal& decal, const CORE::CString& subject, bool isFirstNode, CPlacement& placement );

    /** The roughness and the metalness of the material: a decal has one value for its whole area */
    void GetSurface( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& subject, CPlacement& placement );

    void ReportApproximations( const ASSETCONVERTER::CAssetDecal& decal, const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& subject );

    static UInt32 GetAffects( const ASSETCONVERTER::CAssetDecal& decal, const ASSETCONVERTER::CAssetMaterial& material );

    CDecalArrayCook( const CDecalArrayCook& src );              /**< not implemented */
    CDecalArrayCook& operator=( const CDecalArrayCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    OGRECOMMON::COutputNames& m_names;
    const ASSETCONVERTER::CCookProfile& m_profile;
    ASSETCONVERTER::CConversionReport& m_report;
    GUCEF::vector< CPlacement > m_placements;                   /**< of the first node that shows the decal */
    GUCEF::map< UInt32, CPlacement > m_nodePlacements;          /**< of the other nodes of the decals that depend on their place */
    TSliceVector m_slices[ ARRAY_COUNT ];
    bool m_isUsed[ ARRAY_COUNT ];
    TGraphVector m_graphs;
    TPictureMap m_pictures;                     /**< by the kind of light and the index of the texture; an empty one was not read */
    CORE::CString m_files[ ARRAY_COUNT ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H ? */
