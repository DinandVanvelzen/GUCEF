/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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


#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTSTAGEBACKEND_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTSTAGEBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#include "AssetWorkbenchLib_CIStageFrameCallback.h"
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#include "AssetWorkbenchLib_CIStageEffectsFeature.h"
#include "AssetWorkbenchLib_CStageCapabilities.h"
#include "AssetWorkbenchLib_CStageDecodedImage.h"

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/** The resource locations of a backend that has none: the answers of an empty group */
class CTestStageResourceLocations : public CIStageResourceLocations
{
    public:

    virtual bool IsAvailable( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool AddLocation( const CORE::CString&, const CORE::CString&, bool ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool AddScopedLocation( const CORE::CString&, const CORE::CString&, const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void RemoveGroup( const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool GroupExists( const CORE::CString& ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool InitialiseGroup( const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Exists( const CORE::CString&, const CORE::CString& ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void List( const CORE::CString&, const CORE::CString&, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE { names.clear(); }
    virtual bool Open( const CORE::CString&, const CORE::CString&, CORE::CDynamicBuffer& ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual UInt32 InvalidateListings( const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual UInt32 LoadMaterialScriptsNear( const CORE::CString&, const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual UInt32 LoadCookedMaterialScripts( const CORE::CString&, const CORE::CString&, const CORE::CString::StringVector& ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
};

/** An image decoder that decodes nothing */
class CTestStageImageDecoder : public CIStageImageDecoder
{
    public:

    virtual bool Read( const CORE::CString&, CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {
        image.Clear();
        problem = "the test decoder reads nothing";
        return false;
    }

    virtual bool ReadFirstPicture( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {
        return Read( vfsPath, image, problem );
    }
};

/**
 *  A stage backend that renders nothing and keeps a record: the cook target, the names and the usability are what the test sets, the
 *  objects it hands out are those of an empty line, and it counts what it is asked to do. Two instances with the cook targets
 *  "ogre" and "ogrenext" stand for the two lines of the workbench where a case needs the registry, the choice of the start target or
 *  the lookup of a window to see both
 */
class CTestStageBackend : public CIWorkbenchStageBackend
{
    public:

    explicit CTestStageBackend( const CORE::CString& target, bool usable = true )
        : CIWorkbenchStageBackend(), m_target( target ), m_usable( usable ), m_capturesUsable( true ), m_dataFilesThere( true ), m_capabilities(), m_locations(), m_decoder()
        , m_usableChecks( 0 ), m_stagesRequested( 0 ), m_framesRequested( 0 ), m_frameCallbacks( 0 ), m_lastShadowFormat( STAGESHADOWFORMAT_DEPTH16 ), m_lastConstantBias( 0.0f ), m_lastSlopeBias( 0.0f )
    {GUCEF_TRACE;
    }

    CStageCapabilities& Capabilities( void ) { return m_capabilities; }

    /** Whether CheckUsable() says yes; the problem of a backend that is not is "the test backend is switched off" */
    void SetUsable( bool usable ) { m_usable = usable; }

    /** Whether CheckUsable() says yes for the captures; the problem of a backend that makes none is "the test backend makes no captures" */
    void SetCapturesUsable( bool usable ) { m_capturesUsable = usable; }

    /** Whether CheckDataFiles() says yes; the problem of a backend without them is "the data files of the test backend are missing" */
    void SetDataFilesThere( bool there ) { m_dataFilesThere = there; }

    UInt32 GetUsableChecks( void ) const { return m_usableChecks; }
    UInt32 GetStagesRequested( void ) const { return m_stagesRequested; }
    UInt32 GetFramesRequested( void ) const { return m_framesRequested; }
    UInt32 GetFrameCallbackCount( void ) const { return m_frameCallbacks; }
    EStageShadowTextureFormat GetLastShadowFormat( void ) const { return m_lastShadowFormat; }
    Float32 GetLastConstantBias( void ) const { return m_lastConstantBias; }
    Float32 GetLastSlopeBias( void ) const { return m_lastSlopeBias; }

    virtual CORE::CString GetCookTarget( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_target; }
    virtual CORE::CString GetDisplayName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "Test " + m_target; }
    virtual bool CheckUsable( EStageUse use, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++const_cast< CTestStageBackend* >( this )->m_usableChecks;
        problem.Clear();
        if ( STAGEUSE_CAPTURES == use && !m_capturesUsable )
        {
            problem = "the test backend makes no captures";
            return false;
        }
        if ( m_usable )
            return true;
        problem = "the test backend is switched off";
        return false;
    }
    virtual bool CheckDataFiles( CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        problem.Clear();
        if ( !m_dataFilesThere )
            problem = "the data files of the test backend are missing";
        return m_dataFilesThere;
    }
    virtual CORE::CString GetWindowBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestLine-" + m_target; }
    virtual CORE::CString GetGuiDriverName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestGui-" + m_target; }
    virtual void GetOffscreenWindowParameters( CORE::CValueList& params ) const GUCEF_VIRTUAL_OVERRIDE { params.DeleteAll(); }
    virtual CORE::CString GetActiveRendererName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "none"; }
    virtual const CStageCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_capabilities; }
    virtual void GetDirectModelExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE { extensions.clear(); }
    virtual void GetDirectSceneExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE { extensions.clear(); }
    virtual void GetMaterialExtensions( CORE::CString::StringSet& extensions ) const GUCEF_VIRTUAL_OVERRIDE { extensions.clear(); }
    virtual CIWorkbenchStage* CreateStage( const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { ++m_stagesRequested; return GUCEF_NULL; }
    virtual void DestroyStage( CIWorkbenchStage* ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual CIStageResourceLocations& GetResourceLocations( void ) GUCEF_VIRTUAL_OVERRIDE { return m_locations; }
    virtual CIStageImageDecoder& GetImageDecoder( void ) GUCEF_VIRTUAL_OVERRIDE { return m_decoder; }
    virtual CIStagePreparedModel* PrepareModel( const CORE::CString&, const CORE::CString&, const CAssetLoadControl* ) GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }
    virtual void DiscardPrepared( CIStagePreparedModel* ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool BindStageToSurface( GUI::CDrawSurface&, CIWorkbenchStage&, const GUI::CRect& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool UnbindSurface( GUI::CDrawSurface& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool DrawFrame( GUI::TWindowContextPtr, CIStageFrameCallback& ) GUCEF_VIRTUAL_OVERRIDE { ++m_framesRequested; return false; }
    virtual void AddFrameCallback( CIStageFrameCallback* ) GUCEF_VIRTUAL_OVERRIDE { ++m_frameCallbacks; }
    virtual void RemoveFrameCallback( CIStageFrameCallback* ) GUCEF_VIRTUAL_OVERRIDE { if ( m_frameCallbacks > 0 ) --m_frameCallbacks; }
    virtual UInt32 ProbeMaxRenderTile( UInt32 wanted ) GUCEF_VIRTUAL_OVERRIDE { return wanted; }
    virtual void SetShadowTextureFormat( EStageShadowTextureFormat format ) GUCEF_VIRTUAL_OVERRIDE { m_lastShadowFormat = format; }
    virtual void SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias ) GUCEF_VIRTUAL_OVERRIDE { m_lastConstantBias = constantBias; m_lastSlopeBias = slopeScaleBias; }
    virtual CIStageEffectsFeature* GetEffectsFeature( void ) GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    private:

    CORE::CString m_target;
    bool m_usable;
    bool m_capturesUsable;
    bool m_dataFilesThere;
    CStageCapabilities m_capabilities;
    CTestStageResourceLocations m_locations;
    CTestStageImageDecoder m_decoder;
    UInt32 m_usableChecks;
    UInt32 m_stagesRequested;
    UInt32 m_framesRequested;
    UInt32 m_frameCallbacks;
    EStageShadowTextureFormat m_lastShadowFormat;
    Float32 m_lastConstantBias;
    Float32 m_lastSlopeBias;
};

/** A window that says which graphics API it was made for */
class CTestStageWindow : public GUI::CWindowContext
{
    public:

    explicit CTestStageWindow( const CORE::CString& graphicsApi ) : GUI::CWindowContext(), m_graphicsApi( graphicsApi ) {}

    virtual UInt32 GetWidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 16; }
    virtual UInt32 GetHeight( void ) const GUCEF_VIRTUAL_OVERRIDE { return 16; }
    virtual UInt32 GetID( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }
    virtual bool IsActive( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "test"; }
    virtual void SetGuiContext( GUI::TGuiContextPtr& ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual GUI::TGuiContextPtr GetGuiContext( void ) GUCEF_VIRTUAL_OVERRIDE { return GUI::TGuiContextPtr(); }
    virtual CORE::CString GetProperty( const CORE::CString& propertyName ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return "GRAPHICS_API" == propertyName ? m_graphicsApi : CORE::CString::Empty;
    }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "CTestStageWindow";
        return name;
    }

    private:

    CORE::CString m_graphicsApi;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTSTAGEBACKEND_H ? */
