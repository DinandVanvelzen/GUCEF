/*
 *  AssetWorkbenchLib: the viewport tool that adds a chain of bones along a tube of the model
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

#ifndef ASSETWORKBENCHLIB_CADDCHAINTOOL_H
#define ASSETWORKBENCHLIB_CADDCHAINTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H
#include "AssetWorkbenchLib_CRigAuthoringTool.h"
#define ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H
#endif /* ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_SCHAINOPTIONS_H
#include "AssetWorkbenchLib_SChainOptions.h"
#define ASSETWORKBENCHLIB_SCHAINOPTIONS_H
#endif /* ASSETWORKBENCHLIB_SCHAINOPTIONS_H ? */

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
 *  Add chain: the joint selected when the tool starts is the attach joint. A click
 *  on the surface of the model is the end of the chain (the tail tip): the centre line from the attach joint to it is fitted along
 *  the surface (CRigSurfaceProbe::FitChain(), geodesic bands, so a curled tail is followed) and the chain is shown as a preview.
 *  The options (SChainOptions: the bone count, even or tapered spacing, the name, whether the joints below the attach joint are
 *  replaced, automatic weights) fit it again when they change. Accept() (Enter, or Create of the chain options form) commits one
 *  step of the history: a deleteBone per replaced joint (its weights to the nearest new bone), then the addChain with the fit
 *  parameters. With automatic weights the session then weights the region of the chain (CRigEditSession::StartAutoWeights()).
 *
 *  The chain stays editable: its joints move in Bind mode, bones are inserted and deleted from the Rig menu, and Refit() fits it
 *  again with another bone count from the parameters its addChain operation keeps, as one step.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAddChainTool : public CRigAuthoringTool
{
    public:

    CAddChainTool( CIWorkbenchStage& stage, const COrbitController& controller, CRigSelection& selection, CRigEditSession& session );
    virtual ~CAddChainTool();

    virtual bool Start( CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Accept( CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool PickSurface( const TPoint& point, const TVector& normal, CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE;

    /** The options; a chain that is previewed is fitted again with them */
    void SetOptions( const SChainOptions& options );
    const SChainOptions& GetOptions( void ) const;

    /** The joint the chain hangs from */
    const CORE::CString& GetAttach( void ) const;

    /** Whether a chain is fitted and waits for Accept() */
    bool HasPreview( void ) const;

    /** The fit of the preview: N + 1 joints, the attach joint first */
    const CRigSurfaceProbe::TFitter::SResult& GetFit( void ) const;

    /** The names the joints of the chain get */
    const CORE::CString::StringVector& GetChainNames( void ) const;

    /** The joints that "Replace existing descendants" removes (all joints below the attach joint) */
    const CORE::CString::StringVector& GetReplacedJoints( void ) const;

    /**
     *  Fits a chain the session added before again with another bone count: the chain of the addChain operation that added 'chainJoint'
     *  is replaced (its weights to the nearest new bone) by a new fit from its attach joint to its tip, as one step; then automatic
     *  weights when the options ask for them. False with the reason
     */
    bool Refit( const CORE::CString& chainJoint, UInt32 boneCount, CORE::CString& message );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void BuildPreview( GEOMETRY::CDebugDrawList& list ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnEnded( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool Fit( CORE::CString& message );
    void UpdateNames( void );
    bool FitFrom( const CORE::CString& attach, const TPoint& tip, UInt32 boneCount, CRigSurfaceProbe::TFitter::SResult& fit, CORE::CString& message );
    static CORE::CString DescribeFitFailure( CRigSurfaceProbe::TFitter::EFitStatus status );

    CAddChainTool( const CAddChainTool& src );
    CAddChainTool& operator=( const CAddChainTool& src );

    private:

    SChainOptions m_options;
    CORE::CString m_attach;
    bool m_hasTip;
    TPoint m_tip;
    bool m_hasPreview;
    CRigSurfaceProbe::TFitter::SResult m_fit;
    CORE::CString::StringVector m_names;
    CORE::CString::StringVector m_replaced;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CADDCHAINTOOL_H ? */
