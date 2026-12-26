/*
 *  AssetWorkbenchLib: a source model and its reduced result side by side in the stage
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

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H
#include "AssetWorkbenchLib_CSurfaceInspectionJob.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONJOB_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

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

namespace ASSETCONVERTER { class CAssetScene; }

namespace ASSETWORKBENCH {

class CIStageModel;
class CIWorkbenchStage;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Up to two models in the stage: a source and the result of its conversion. One of them stands in the middle, or both stand beside each
 *  other as the camera sees them, the source at the left. Both keep the direction they are looked at from, so a turn of the camera shows the
 *  same side of both. They are models of the stage of their own, beside the model of the workbench (CModelView).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSurfaceInspectionView
{
    public:

    enum EShown
    {
        SHOWN_RESULT = 0    ,
        SHOWN_SOURCE        ,
        SHOWN_BOTH          ,
        SHOWN_COUNT
    };

    explicit CSurfaceInspectionView( CIWorkbenchStage& stage );
    ~CSurfaceInspectionView();

    /** Shows what the stage builds of a scene with one mesh. 'bounds' is the box of the scene */
    bool LoadScene( CSurfaceInspectionJob::ESide side, const ASSETCONVERTER::CAssetScene& scene, const GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds, CORE::CString& problem );

    /** Shows a file of a resource group that the stage loads itself; it gets the size of 'bounds'. 'isPainted': its vertex colours are what is to be seen */
    bool LoadFile( CSurfaceInspectionJob::ESide side, const CORE::CString& group, const CORE::CString& name, const GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds, bool isPainted, CORE::CString& problem );

    /** Takes both models out of the stage */
    void Unload( void );

    bool HasModel( CSurfaceInspectionJob::ESide side ) const;
    bool IsLoaded( void ) const;

    /** The model of a side, GUCEF_NULL without one. It belongs to the view */
    CIStageModel* GetModel( CSurfaceInspectionJob::ESide side ) const;

    /** Which models are to be seen; a side without a model leaves its place to the other one */
    void SetShown( EShown shown );
    EShown GetShown( void ) const;

    /** Whether both stand beside each other */
    bool IsSideBySide( void ) const;

    /** Puts the models where a camera with this yaw sees them side by side; nothing happens while they stand so */
    void Arrange( Float32 yaw );

    /** How far a model is moved from the middle */
    void GetOffset( CSurfaceInspectionJob::ESide side, Float32& x, Float32& y, Float32& z ) const;

    /** The sphere around what is shown, whatever the yaw */
    void GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const;

    private:

    typedef GEOMETRY::CTAxisAlignedBox3D< Float32 > TBox;

    class CSide
    {
        public:

        CSide( void );

        private:

        friend class CSurfaceInspectionView;

        CIStageModel* m_model;
        TBox m_bounds;              /**< of the scene */
        Float32 m_scale;            /**< of the model in the stage to that of the scene */
        Float32 m_base[ 3 ];        /**< what puts the scaled model where the scene has it */
        Float32 m_offset[ 3 ];
    };

    CSurfaceInspectionView( const CSurfaceInspectionView& src );              /**< not implemented */
    CSurfaceInspectionView& operator=( const CSurfaceInspectionView& src );   /**< not implemented */

    bool OnLoaded( CSide& side, const TBox& bounds );
    void Remove( CSide& side );
    bool IsSeen( UInt32 side ) const;

    /** The box around both models */
    TBox GetSharedBox( void ) const;

    CIWorkbenchStage& m_stage;
    CSide m_sides[ CSurfaceInspectionJob::SIDE_COUNT ];
    EShown m_shown;
    Float32 m_yaw;
    bool m_isArranged;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H ? */
