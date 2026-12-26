/*
 *  assetcookerOGRECOMMON: Cooks the rig logic of a scene of an asset of the intermediate into .guprig.<codec> files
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


#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H
#include "assetcookerOGRECOMMON_CSceneNodeFinder.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSCENENODEFINDER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H
#include "AssetConverterLib_CRigLogicConverter.h"
#define ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H
#endif /* ASSETCONVERTERLIB_CRIGLOGICCONVERTER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRIGLOGICCOOK_H
#include "assetcookerOGRECOMMON_CRigLogicCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRIGLOGICCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRIGLOGICCOOK_H ? */

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

const char* const CRigLogicCook::NodePropertyName = "gucefRigLogic";

CRigLogicCook::CRigLogicCook( const ASSETCONVERTER::CAssetScene& scene     ,
                              OGRECOMMON::COutputNames& names                          ,
                              ASSETCONVERTER::CConversionReport& report    ,
                              const CORE::CString& sourceName           )
    : m_scene( scene )
    , m_names( names )
    , m_report( report )
    , m_sourceName( sourceName )
    , m_sidecar( GUCEF_NULL )
    , m_files()
    , m_codec( CDataObjectCook::DefaultCodec )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigLogicCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_sidecar = &sidecar;
}

/*-------------------------------------------------------------------------*/

void
CRigLogicCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec.Lowercase();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigLogicCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicCook::Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    m_files.clear();
    if ( m_scene.m_rigLogics.empty() )
        return true;

    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, sceneStem, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting +
                           " is not registered: " + CORE::UInt32ToString( (UInt32) m_scene.m_rigLogics.size() ) + " rig logic(s) not written" );
        return false;
    }

    // the facts of the sidecar with the arrays of the scene, else the rigs of the scene as they are
    ASSETCONVERTER::CAssetRigLogic::TRigLogicVector rigs( m_scene.m_rigLogics );
    ASSETCONVERTER::CAssetRigLogic::TRigLogicVector facts;
    if ( GUCEF_NULL != m_sidecar && ASSETCONVERTER::CConversionSidecar::ReadRigLogics( *m_sidecar, facts ) && facts.size() == rigs.size() )
        for ( size_t r=0; r<rigs.size(); ++r )
        {
            if ( facts[ r ].TakeArrays( rigs[ r ] ) )
            {
                if ( facts[ r ].skin < 0 && rigs[ r ].skin >= 0 )
                    facts[ r ].skin = rigs[ r ].skin;
                rigs[ r ] = facts[ r ];
            }
            else
                m_report.AddWarning( m_sourceName, sceneStem, "rig logic " + CORE::UInt32ToString( (UInt32) r ) + ": the sidecar and the scene hold other counts of joint groups, solvers or poses: the rig is cooked as the scene holds it" );
        }

    GUCEF::map< UInt32, UInt32 > perNode;
    bool ok = true;
    for ( size_t r=0; r<rigs.size(); ++r )
    {
        const ASSETCONVERTER::CAssetRigLogic& rig = rigs[ r ];
        const CORE::CString label = rig.name.IsNULLOrEmpty() ? "rig logic " + CORE::UInt32ToString( (UInt32) r ) : "rig logic " + rig.name;
        ANIMATION::CRigLogicDefinition definition;
        if ( !ASSETCONVERTER::CRigLogicConverter::ToDefinition( rig, &m_scene, definition, m_report, m_sourceName ) )
            continue;
        const CORE::CString fileName = m_names.MakeFileName( rig.name.IsNULLOrEmpty() ? "rigLogic" + CORE::UInt32ToString( (UInt32) r ) : rig.name, CORE::CString( ASSETCONVERTER::CRigLogicConverter::FileExtension ) + "." + m_codec, "rigLogic" );
        CORE::CDynamicBuffer bytes( 4096, true );
        if ( !ASSETCONVERTER::CRigLogicConverter::ToFile( definition, bytes, m_report, m_sourceName, fileName ) )
        {
            ok = false;
            continue;
        }
        if ( GUCEF_NULL == addFile || !addFile( context, fileName, bytes, CORE::CString::StringVector() ) )
        {
            ok = false;
            continue;
        }
        m_files.push_back( fileName );

        const Int32 node = CSceneNodeFinder::FindNodeOfSkin( m_scene, rig.skin );
        if ( node < 0 )
        {
            m_report.AddWarning( m_sourceName, fileName, "no node of the scene has the skin of the rig: the node property " + CORE::CString( NodePropertyName ) + " is not set" );
            continue;
        }
        UInt32& seen = perNode[ (UInt32) node ];
        sceneSink.SetNodeProperty( (UInt32) node, "str", seen > 0 ? CORE::CString( NodePropertyName ) + "_" + CORE::UInt32ToString( seen + 1 ) : CORE::CString( NodePropertyName ), fileName );
        ++seen;
    }
    m_report.AddInfo( m_sourceName, sceneStem, "rig logic written: " + CORE::UInt32ToString( (UInt32) m_files.size() ) + " file(s) of " + CORE::UInt32ToString( (UInt32) rigs.size() ) + " rig(s)" );
    return ok;
}

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */
