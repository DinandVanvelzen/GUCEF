/*
 *  AssetWorkbenchLib: what a conversion says about the textures it baked for a reduced model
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

#ifndef ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#define ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  What the step "TransferSurface" of a conversion wrote about its work: a record per texture set in the extras of the sidecar, and beside
 *  the pictures of the bake a file per mesh with the comparison of the result with its source, and a contact sheet of it.
 *
 *  Without records the conversion baked nothing: IsEmpty(). It can be read on any thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSurfaceTransferReport
{
    public:

    /** What was measured from one place */
    class ASSETWORKBENCHLIB_PUBLIC_CPP CView
    {
        public:

        CView( void );

        Float32 GetDistance( void ) const { return m_distance; }            /**< metres */
        Float32 GetElevation( void ) const { return m_elevation; }          /**< degrees */
        UInt32 GetDirection( void ) const { return m_direction; }
        Float32 GetDifference( void ) const { return m_difference; }        /**< 0 to 1 */
        Float32 GetLocalDifference( void ) const { return m_localDifference; }
        bool IsAboveLimit( void ) const { return m_isAboveLimit; }

        private:

        friend class CSurfaceTransferReport;

        Float32 m_distance;
        Float32 m_elevation;
        UInt32 m_direction;
        Float32 m_difference;
        Float32 m_localDifference;
        bool m_isAboveLimit;
    };
    typedef GUCEF::vector< CView > TViewVector;

    /** The comparison of the baked parts of a mesh with their source */
    class ASSETWORKBENCHLIB_PUBLIC_CPP CComparison
    {
        public:

        CComparison( void );

        const CORE::CString& GetMesh( void ) const { return m_mesh; }
        Float32 GetDifference( void ) const { return m_difference; }        /**< the largest of the views, 0 to 1 */
        Float32 GetOutlineDifference( void ) const { return m_outlineDifference; }
        Float32 GetLocalDifference( void ) const { return m_localDifference; }
        Float32 GetAddedFlicker( void ) const { return m_addedFlicker; }
        bool IsAboveLimit( void ) const { return m_isAboveLimit; }
        const TViewVector& GetViews( void ) const { return m_views; }
        /** The VFS path of the contact sheet, empty when there is none */
        const CORE::CString& GetSheet( void ) const { return m_sheet; }

        private:

        friend class CSurfaceTransferReport;

        CORE::CString m_mesh;
        CORE::CString m_sheet;
        Float32 m_difference;
        Float32 m_outlineDifference;
        Float32 m_localDifference;
        Float32 m_addedFlicker;
        bool m_isAboveLimit;
        TViewVector m_views;
    };
    typedef GUCEF::vector< CComparison > TComparisonVector;

    /** A set of textures that was made */
    class ASSETWORKBENCHLIB_PUBLIC_CPP CTextureSet
    {
        public:

        CTextureSet( void );

        const CORE::CString& GetMesh( void ) const { return m_mesh; }
        const CORE::CString& GetMaterial( void ) const { return m_material; }
        const CORE::CString& GetMethod( void ) const { return m_method; }
        const CORE::CString& GetReason( void ) const { return m_reason; }   /**< why the method was taken */
        UInt32 GetTextureSize( void ) const { return m_textureSize; }
        UInt32 GetIslands( void ) const { return m_islands; }               /**< of a new layout, else 0 */
        Float32 GetCover( void ) const { return m_cover; }                  /**< the part of the texture that the islands cover */
        Float32 GetMissedPart( void ) const { return m_missedPart; }        /**< the part of the samples whose ray found no source */
        Float32 GetDeviation( void ) const { return m_deviation; }          /**< the largest one, in the units of the scene */
        /** The VFS path of the picture that shows which texels missed the source; empty when the bake wrote none */
        const CORE::CString& GetMissedPicture( void ) const { return m_missedPicture; }

        private:

        friend class CSurfaceTransferReport;

        CORE::CString m_mesh;
        CORE::CString m_material;
        CORE::CString m_method;
        CORE::CString m_reason;
        CORE::CString m_missedPicture;
        UInt32 m_textureSize;
        UInt32 m_islands;
        Float32 m_cover;
        Float32 m_missedPart;
        Float32 m_deviation;
    };
    typedef GUCEF::vector< CTextureSet > TTextureSetVector;

    static const Float32 MissedLimit;       /**< above this part of missed samples a texture set asks for a look */

    CSurfaceTransferReport( void );

    void Clear( void );

    /** The sidecar of the asset in the folder of the intermediate with what the bake wrote beside it. False when there is no sidecar that can be read */
    bool Load( const CORE::CString& intermediateVfsFolder, const CORE::CString& assetPath );

    /** The records of a sidecar, without the comparisons */
    void ReadSidecar( const CORE::CDataNode& sidecar );

    /** Adds the comparison of a mesh; 'sheet' is the VFS path of its contact sheet or empty */
    void AddComparison( const CORE::CDataNode& document, const CORE::CString& sheet );

    bool IsEmpty( void ) const;
    const TTextureSetVector& GetTextureSets( void ) const;
    const TComparisonVector& GetComparisons( void ) const;

    /** The texture set with the material; GUCEF_NULL when the bake did not make it */
    const CTextureSet* FindTextureSet( const CORE::CString& material ) const;

    /** The largest difference that was measured from the place, over all meshes; false when no view is near it. The elevation is in degrees */
    bool FindView( Float32 distance, Float32 elevation, UInt32 direction, CView& view ) const;

    /** Whether a comparison is above its limits or more than MissedLimit of the samples of a set missed */
    bool NeedsLook( void ) const;

    /** "newLayout, 1024 x 1024, 12 islands cover 78 %, 0.4 % missed" */
    static CORE::CString Describe( const CTextureSet& set );

    /** "difference 4.1 %, worst area 12 %, outline 0.8 %, 0 % more flicker" */
    static CORE::CString Describe( const CComparison& comparison );

    /** 0.041 as "4.1 %" */
    static CORE::CString GetPercentText( Float32 part );

    private:

    TTextureSetVector m_sets;
    TComparisonVector m_comparisons;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H ? */
