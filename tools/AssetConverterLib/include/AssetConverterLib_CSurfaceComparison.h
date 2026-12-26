/*
 *  AssetConverterLib: how much a mesh looks different from the mesh it was made from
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

#ifndef ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#define ASSETCONVERTERLIB_CSURFACECOMPARISON_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetMesh;
class CAssetScene;
class CConversionReport;
class CMaterialSurfaceSampler;

/**
 *  Compares how two meshes look with their materials, for example a reduced mesh with its source: draws both from the same directions at
 *  the size that they have on a screen at some distances, and measures the difference of the pictures.
 *
 *  The pictures are made by rays on the processor, so a build without a graphics card can do it. They have one light without shadows and
 *  are not what an engine draws; both meshes are drawn in the same way, so what differs is the meshes and their materials. The rays are
 *  parallel: a pixel is as large as it is on the screen for a surface at that distance.
 *
 *  Both meshes are in metres with Y up and in the same place; a mesh whose node turns or scales it has to be moved first (a copy with
 *  CAssetSubMesh::Transform()). Skinned meshes are compared in their rest pose.
 *
 *  The same input gives the same bytes, with one thread and with many.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfaceComparison
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    /** From where the meshes are seen, the light, and what counts as different */
    class ASSETCONVERTERLIB_PUBLIC_CPP CSettings
    {
        public:

        TFloatVector elevations;            /**< of the eye above the horizon in degrees, -90 to 90; default 50 and 65 */
        UInt32 directions;                  /**< the number of directions around the mesh, evenly spread from +Z over +X; default 8 */
        TFloatVector distances;             /**< metres, above 0; default 25, 60 and 200 */
        Float32 verticalFieldOfView;        /**< degrees, default 40 */
        UInt32 screenHeight;                /**< in pixels, default 1080 */
        UInt32 maxPictureSide;              /**< in pixels, default 1024: a mesh that is larger on the screen gets larger pixels, 16 at least */
        UInt32 samplesPerSide;              /**< the least rays of a pixel along each side, 1 to MaxSamplesPerSide, default 2 */
        UInt32 samplesPerPictureSide;       /**< the rays along each side of a small picture, default 512: with few rays per pixel its difference is that of the rays, not of the meshes. 0 for the least only */
        MATH::TFloat32Vector3D towardsLight;    /**< from the mesh to the light, of any length; default ( 0.4, 0.8, 0.45 ) */
        Float32 lightStrength;              /**< what a white surface that faces the light sends back, default 0.8 */
        Float32 ambientStrength;            /**< the same for the light from all sides, default 0.2 */
        Float32 maxDifference;              /**< the limit of CView::difference, default 0.08 */
        Float32 maxLocalDifference;         /**< the limit of CView::localDifference, default 0.3 */
        Float32 maxAddedFlicker;            /**< the limit of CView::GetAddedFlicker(), default 0.03 */
        bool keepsPictures;                 /**< whether the views get their pictures, default true */
        UInt32 threadCount;                 /**< at most, with the calling one; 0, the default: one per logical processor. The program decides how many the thread pool has */

        CSettings( void );

        /** False, with the reason, for values that nothing can be drawn with */
        bool IsValid( CORE::CString& problem ) const;

        /** The side of a pixel in metres on a surface that faces the camera */
        Float32 GetPixelSize( Float32 distance ) const;

        /** The rays of a pixel along each side for a picture with a side of that many pixels */
        UInt32 GetSamplesPerSide( UInt32 pictureSide ) const;
    };

    /**
     *  What was measured from one place. The difference of a pixel is the largest difference of its red, green, blue (as shown on a screen,
     *  multiplied with the opacity) and opacity, 0 to 1
     */
    class ASSETCONVERTERLIB_PUBLIC_CPP CView
    {
        public:

        Float32 elevation;                  /**< degrees */
        UInt32 direction;                   /**< 0 to CSettings::directions - 1 */
        Float32 distance;                   /**< metres */
        Float32 pixelSize;                  /**< metres */
        UInt32 side;                        /**< of the square pictures, in pixels */
        Float32 difference;                 /**< the average over the pixels that one of the meshes covers, over 16 pixels at least: a mesh that covers less hardly shows */
        Float32 outlineDifference;          /**< the part of the covered area, 16 pixels at least, that only one of the meshes covers */
        Float32 localDifference;            /**< the average in the square, an eighth of the picture and at least 4 pixels wide, that differs most: a missing part that is small against the mesh shows here */
        Float32 sourceFlicker;              /**< the difference between the source and the source half a pixel aside, with one ray per pixel: what glitters when the camera moves */
        Float32 resultFlicker;              /**< the same for the result */
        bool isAboveLimit;
        IMAGE::TPixelMapPtr source;         /**< RGBA with 8 bits per channel in sRGB, not multiplied with the opacity; without data when pictures are not kept */
        IMAGE::TPixelMapPtr result;

        CView( void );

        /** How much more the result flickers than the source, 0 when it does not */
        Float32 GetAddedFlicker( void ) const;
    };
    typedef GUCEF::vector< CView > TViewVector;

    /** The views, by distance, then elevation, then direction, in the order of the settings, and the largest values of them */
    class ASSETCONVERTERLIB_PUBLIC_CPP CResult
    {
        public:

        TViewVector views;
        UInt32 directions;                  /**< the views that follow each other with the same distance and elevation */
        Float32 difference;
        Float32 outlineDifference;
        Float32 localDifference;
        Float32 addedFlicker;
        UInt32 viewsAboveLimit;

        CResult( void );

        bool IsAboveLimit( void ) const;
    };

    static const UInt32 SheetGap = 4;           /**< pixels between the pictures of a contact sheet */
    static const UInt32 MaxSheetSide = 16384;
    static const UInt32 MaxSamplesPerSide = 8;

    /**
     *  Compares the surfaces of two samplers that have their mesh.
     *  @return false, with the reason, when the settings are not valid or a mesh has nothing to draw
     */
    static bool Compare( const CMaterialSurfaceSampler& source, const CMaterialSurfaceSampler& result, const CSettings& settings, CResult& comparison, CORE::CString& problem );

    /**
     *  The same for meshes with the materials of a scene, which can be the same one for both. What cannot be read of the materials is a
     *  warning in the report. False also for a material without a fixed surface (CMaterialSurfaceSampler::SetMesh())
     */
    static bool Compare( const CAssetScene& sourceScene, const CAssetMesh& source, const CAssetScene& resultScene, const CAssetMesh& result,
                         const CSettings& settings, CResult& comparison, CConversionReport& report, CORE::CString& problem );

    /** The difference of two pictures of a view on black, opaque: per channel, a lost or added area bright. False for pictures of different sizes or kinds */
    static bool MakeDifference( const IMAGE::CPixelMap& source, const IMAGE::CPixelMap& result, IMAGE::TPixelMapPtr& difference );

    /**
     *  One picture of all views, opaque RGBA: a column per direction, and for each distance and elevation a row of the source on grey, one of
     *  the result and one of the difference. Small pictures are enlarged by whole pixels. Views above a limit have a red frame.
     *  @param cellSide the side of a picture in the sheet at most, in pixels
     *  @return false, with the reason, without pictures or when the sheet is larger than MaxSheetSide
     */
    static bool MakeContactSheet( const CResult& comparison, UInt32 cellSide, IMAGE::TPixelMapPtr& sheet, CORE::CString& problem );

    /** Writes the largest values to the current asset of the report: an information, or a warning that names the worst view when a limit is passed */
    static void Report( const CResult& comparison, const CSettings& settings, const CORE::CString& subject, CConversionReport& report );

    private:

    CSurfaceComparison( void );
    ~CSurfaceComparison();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACECOMPARISON_H ? */
