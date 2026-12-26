/*
 *  assetcookerOGRENEXT: the array textures of the layers of a surface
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_IMAGE_ETYPES_H
#include "gucefIMAGE_ETypes.h"
#define GUCEF_IMAGE_ETYPES_H
#endif /* GUCEF_IMAGE_ETYPES_H ? */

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
 *  Makes array textures with a material in each slice, for a surface that mixes layers (COgreNextLayeredSurface of pluginglueOGRENEXT).
 *
 *  The cook setting "layerArrays" is a list of objects, a set of arrays each:
 *
 *      { "name": "ground", "size": 1024, "layers": [ { "material": "Gravel", "porosity": 0.6 }, { "material": "Rock", "isWall": true } ] }
 *
 *      size       the largest side of a slice; without it that of the textures. The texture size of the profile and MaxSliceSize limit it too
 *      material   the name of a material of the asset, whose slice is its place in the list
 *      porosity   how much a wet layer darkens, 0 to 1, 0.5 without it
 *      isWall     the rows of the pictures go upwards, as the layers of walls are drawn; without it they go along +Z as those of the ground
 *
 *  The files are arrays of one size with all mipmaps:
 *
 *  - <stem>.<name>.layercolours.oitd: the base colour in sRGB with the height in alpha
 *  - <stem>.<name>.layernormals.oitd: x and y of the normal along the columns and the rows of the slice, 0.5 for 0
 *  - <stem>.<name>.layersurfaces.oitd: roughness, occlusion, porosity, and the emission as a part of 1
 *
 *  The formats are those of the profile when they are block formats of DDS files with enough channels, else BC7 and BC5, else plain ones with 8 bits, which is reported.
 *
 *  The height is that of the extension GUCEF_terrain_layer of the material: heightTexture (index into the textures of the scene) with heightChannel, or heightConstant;
 *  0.5 without it. The metalness is a value of the layer of the surface and not in the arrays.
 *
 *  A texel of a mipmap, or of a slice that is smaller than its picture, covers normals of several directions. Their variation widens its roughness, so that a rough surface
 *  that is far away does not glitter: see WidenRoughness().
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CLayerArrayCook
{
    public:

    enum ELimits
    {
        MinSliceSize = 4        ,
        MaxSliceSize = 4096     ,
        MaxSliceCount = 256
    };

    enum EArray
    {
        ARRAY_COLOUR = 0    ,
        ARRAY_NORMAL        ,
        ARRAY_SURFACE       ,
        ARRAY_COUNT
    };

    typedef OGRECOMMON::CDataObjectCookContext::TFileCallback TFileCallback;

    /** The name of the cook setting */
    static const CORE::CString SettingName;

    /** The objects must outlive the cook */
    CLayerArrayCook( const ASSETCONVERTER::CAssetScene& scene    ,
                     OGRECOMMON::COutputNames& names             ,
                     const ASSETCONVERTER::CCookProfile& profile ,
                     ASSETCONVERTER::CConversionReport& report   );

    ~CLayerArrayCook();

    /** Makes the arrays that the settings of the cook ask for, none without the setting. False, reported, when one of them cannot be made */
    bool Cook( const CORE::CDataNode& settings, const CORE::CString& stem, TFileCallback addFile, void* context );

    /** The names of the arrays that were written */
    const CORE::CString::StringVector& GetFiles( void ) const;

    /**
     *  The roughness of a texel that covers normals of several directions. 'roughness4' is the mean of the fourth power of the roughness, which is the square of the
     *  width of the GGX lobe, 'length' the length of the mean of the unit normals. The normals are taken as a von Mises-Fisher distribution, whose width is added
     */
    static Float32 WidenRoughness( Float32 roughness4, Float32 length );

    private:

    typedef GUCEF::vector< Float32 > TFloatVector;

    /** What the setting says of a slice */
    class CLayer
    {
        public:

        CLayer( void );

        Int32 material;
        Float32 porosity;
        bool isWall;
    };
    typedef GUCEF::vector< CLayer > TLayerVector;

    /** The values of a slice at one level, four for each texel */
    class CLevel
    {
        public:

        TFloatVector colours;       /**< linear, the height */
        TFloatVector normals;       /**< the mean of the unit normals, the mean of the fourth power of the roughness */
        TFloatVector surfaces;      /**< nothing, occlusion, porosity, emission */
    };

    bool ReadLayers( const CORE::CDataNode& set, const CORE::CString& subject, TLayerVector& layers );

    /** The largest side of the pictures of the layers as a power of two within the limits */
    bool GetSliceSize( const CORE::CDataNode& set, const TLayerVector& layers, UInt32& size );

    /** The texels of a texture, four values each, NULL for a slot that has none. False, reported, when it cannot be read */
    bool GetPicture( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour, UInt32& width, UInt32& height, TFloatVector& texels );

    /** The same with the size of a slice; 'isNormal' and 'isRoughness' say what the values are turned into before they are filtered. Without a texture every value is 1 */
    bool GetSlicePicture( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour, bool isNormal, bool isRoughness, Float32 factor, UInt32 size, TFloatVector& texels );

    bool MakeLayer( const CLayer& layer, UInt32 size, CLevel& level );

    static void FlipRows( UInt32 size, TFloatVector& texels );

    /** Half the size */
    static void MakeHalf( const TFloatVector& texels, UInt32 size, TFloatVector& half );

    /** The 8 bit values of an array */
    static void StoreTexels( EArray kind, const CLevel& level, UInt32 size, UInt8* rgba );

    /** The block format, empty for a plain one */
    CORE::CString GetBlockFormat( EArray kind ) const;

    bool WriteArrays( const TLayerVector& layers, UInt32 size, const CORE::CString& name, TFileCallback addFile, void* context );

    CLayerArrayCook( const CLayerArrayCook& src );              /**< not implemented */
    CLayerArrayCook& operator=( const CLayerArrayCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    OGRECOMMON::COutputNames& m_names;
    const ASSETCONVERTER::CCookProfile& m_profile;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString::StringVector m_files;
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H ? */
