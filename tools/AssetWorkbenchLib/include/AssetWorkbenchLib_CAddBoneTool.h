/*
 *  AssetWorkbenchLib: the viewport tool that adds one bone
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

#ifndef ASSETWORKBENCHLIB_CADDBONETOOL_H
#define ASSETWORKBENCHLIB_CADDBONETOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H
#include "AssetWorkbenchLib_CRigAuthoringTool.h"
#define ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H
#endif /* ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H ? */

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
 *  Add bone: the joint selected when the tool starts is the parent (none selected, or a model
 *  without a skeleton: the new bone is a root bone). A click on the surface of the model places the new joint in the middle of the
 *  volume under that point (CRigSurfaceProbe::PlaceJoint()); it is shown as a preview with its bone from the parent, and another
 *  click places it again. Enter (Accept()) commits an addBone operation, selects the new bone and ends the tool.
 *
 *  The new bone points from its parent to its joint (local +Y), with the up axis of the parent; a root bone is not turned. Its name
 *  is "<parent>_child<n>" (a root bone "RootBone"), or the one SetName() gave.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAddBoneTool : public CRigAuthoringTool
{
    public:

    static const CORE::CString RootBoneName;

    CAddBoneTool( CIWorkbenchStage& stage, const COrbitController& controller, CRigSelection& selection, CRigEditSession& session );
    virtual ~CAddBoneTool();

    virtual bool Start( CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Accept( CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool PickSurface( const TPoint& point, const TVector& normal, CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE;

    /** The name of the next bone that is added (it holds until one is added); empty for the default */
    void SetName( const CORE::CString& name );

    /** The parent of the bone to add, empty for a root bone */
    const CORE::CString& GetParent( void ) const;

    /** Whether a joint is placed and waits for Accept(), and where (in the space of the model) */
    bool HasPreview( void ) const;
    const TPoint& GetPreviewJoint( void ) const;

    /** The name the bone gets: the one SetName() gave, or the default */
    CORE::CString GetBoneName( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void BuildPreview( GEOMETRY::CDebugDrawList& list ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnEnded( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAddBoneTool( const CAddBoneTool& src );
    CAddBoneTool& operator=( const CAddBoneTool& src );

    private:

    CORE::CString m_parent;
    CORE::CString m_name;
    bool m_hasPreview;
    TPoint m_surfacePoint;
    TPoint m_joint;
    Float64 m_radius;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CADDBONETOOL_H ? */
