/*
 *  assetpluginUNREAL: SoundConcurrency assets as sound concurrency data objects of the intermediate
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#include "assetpluginUNREAL_CUnrealSoundCueConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H ? */

#include "assetpluginUNREAL_CUnrealSoundConcurrencyConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealSoundConcurrencyConverter::AddToScene( CUnrealPackage& package                     ,
                                              UInt32 exportIndex                          ,
                                              const CORE::CString& sourcePath             ,
                                              ASSETCONVERTER::CAssetScene& scene          ,
                                              ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    if ( exportIndex >= package.GetExports().size() )
        return false;
    const CORE::CString name = package.GetExports()[ exportIndex ].objectName;
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        report.AddError( "unreal", name, cache.GetError() );
        return false;
    }

    // the settings are tagged properties: the ones that are not there have the defaults of the engine
    const CORE::CDataNode* settings = root->FindChild( "Concurrency" );
    CORE::CDataNode empty( "Concurrency" );
    AUDIO::SAudioFxConcurrencyGroup group;
    CORE::CString::StringVector notes;
    CUnrealSoundConverter::ReadConcurrencyGroup( GUCEF_NULL != settings ? *settings : empty, group, notes );
    group.id = package.GetSummary().packageName + "." + name;
    if ( !group.IsValid() )
    {
        report.AddError( "unreal", name, "the sound concurrency is not valid: the volume scale or the retrigger time is out of range" );
        return false;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddInfo( "unreal", name, notes[ n ] );

    ASSETCONVERTER::CAssetDataObject object( name, ASSETCONVERTER::CAssetDataObject::KindSoundConcurrency );
    object.m_className = "SoundConcurrency";
    object.m_sourcePath = sourcePath;
    object.m_payload.SetAttribute( "id", group.id );
    object.m_payload.SetAttribute( "maxInstances", group.maxInstances );
    object.m_payload.SetAttribute( "resolution", CORE::CString( AUDIO::CAudioFxDefinition::ResolutionToString( group.resolution ) ) );
    object.m_payload.SetAttribute( "volumeScale", group.volumeScale );
    object.m_payload.SetAttribute( "retriggerTime", group.retriggerTime );
    object.m_payload.SetAttribute( "perOwner", group.perOwner );
    scene.m_dataObjects.push_back( object );
    report.AddInfo( "unreal", name, "Sound concurrency: at most " + CORE::UInt32ToString( group.maxInstances ) + " plays, " + AUDIO::CAudioFxDefinition::ResolutionToString( group.resolution ) +
                    ( group.perOwner ? ", counted per owner" : ", counted over all owners" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealSoundConcurrencyConverter::ReportUsage( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    for ( size_t o=0; o<scene.m_dataObjects.size(); ++o )
    {
        const ASSETCONVERTER::CAssetDataObject& object = scene.m_dataObjects[ o ];
        if ( ASSETCONVERTER::CAssetDataObject::KindSoundConcurrency != object.m_kind )
            continue;
        const CORE::CString id = object.m_payload.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty );
        UInt32 users = 0;
        for ( size_t e=0; e<scene.m_audioEffects.size(); ++e )
        {
            AUDIO::CAudioFxDefinition::TConcurrencyGroupVector groups;
            scene.m_audioEffects[ e ].definition.GetConcurrencyGroups( groups );
            for ( size_t g=0; g<groups.size(); ++g )
                if ( groups[ g ].id == id )
                {
                    ++users;
                    break;
                }
        }
        report.AddInfo( "unreal", object.m_name, "The sound concurrency is used by " + CORE::UInt32ToString( users ) + " sound(s) of this import" );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
