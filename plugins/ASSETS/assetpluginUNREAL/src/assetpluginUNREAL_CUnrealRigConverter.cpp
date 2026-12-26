/*
 *  assetpluginUNREAL: Converts an IK rig or retargeter document of Unreal into a rig document of the scene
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

#include <algorithm>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H
#include "assetpluginUNREAL_CUnrealRigConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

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

namespace {

/** The member of the settings of a document node, "" when absent */
CORE::CString
TextOf( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValue( name ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

UInt32
CountChildren( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.FindChild( name );
    return GUCEF_NULL == child ? 0 : child->GetNrOfDirectChildNodes();
}

/*-------------------------------------------------------------------------*/

/** "6 bones, 3 chains, 4 goals, solver fullBodyIK" */
CORE::CString
DescribeIkRig( const CORE::CDataNode& document )
{GUCEF_TRACE;

    const CORE::CDataNode* skeleton = document.FindChild( "skeleton" );
    const UInt32 bones = GUCEF_NULL == skeleton ? 0 : CountChildren( *skeleton, "bones" );
    CORE::CString text = CORE::UInt32ToString( bones ) + " bones, " + CORE::UInt32ToString( CountChildren( document, "chains" ) ) + " chains, " +
                         CORE::UInt32ToString( CountChildren( document, "goals" ) ) + " goals";
    const CORE::CDataNode* solvers = document.FindChild( "solvers" );
    if ( GUCEF_NULL == solvers || 0 == solvers->GetNrOfDirectChildNodes() )
        return text + ", no solver";
    for ( const CORE::CDataNode* solver = solvers->GetFirstChild(); GUCEF_NULL != solver; solver = solver->GetNext() )
        text += ", solver " + TextOf( *solver, "type" );
    return text;
}

/*-------------------------------------------------------------------------*/

/** "F2 form, 7 ops, 50 chains" */
CORE::CString
DescribeRetargeter( const CORE::CDataNode& document )
{GUCEF_TRACE;

    const CORE::CString form = TextOf( document, "unrealForm" );
    return ( form.IsNULLOrEmpty() ? CORE::CString( "retargeter" ) : form + " form" ) + ", " + CORE::UInt32ToString( CountChildren( document, "ops" ) ) + " ops, " +
           CORE::UInt32ToString( CountChildren( document, "chainMap" ) ) + " chains mapped";
}

/*-------------------------------------------------------------------------*/

/**
 *  Gives a rig reference of a retargeter the path of its asset in the pack: the member holds the object path of the asset as
 *  the reader wrote it, the object member names the rig in that asset. An asset that is not in the pack leaves the object path
 *  as it is and drops the object member, which tells the exporter not to rewrite it.
 */
void
ResolveRigReference( ASSETCONVERTER::CAssetRigDocument& document, const char* member, const char* objectMember, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString objectPath = TextOf( document.document, member );
    if ( objectPath.IsNULLOrEmpty() )
    {
        document.document.DelAttribute( objectMember );
        return;
    }
    CORE::CString vfsPath;
    if ( resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath ) )
    {
        document.document.SetAttribute( member, vfsPath );
        if ( document.references.end() == std::find( document.references.begin(), document.references.end(), vfsPath ) )
            document.references.push_back( vfsPath );
        return;
    }
    document.document.DelAttribute( objectMember );
    report.AddInfo( "unreal", document.name, "The IK rig " + objectPath + " is not in the pack: the retargeter keeps its path" );
}

}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigConverter::AddToScene( const ASSETCONVERTER::CAssetRigDocument& document, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !ASSETCONVERTER::CAssetRigDocument::IsKnownKind( document.kind ) )
    {
        report.AddSkipped( "unreal", document.name, "Class " + document.kind + ": the document kind is not known" );
        return false;
    }
    ASSETCONVERTER::CAssetRigDocument added = document;

    // the name is unique per kind within a scene
    const CORE::CString baseName = added.name;
    for ( UInt32 suffix=2; ; ++suffix )
    {
        bool taken = false;
        for ( size_t i=0; i<scene.m_rigDocuments.size() && !taken; ++i )
            taken = scene.m_rigDocuments[ i ].kind == added.kind && scene.m_rigDocuments[ i ].name == added.name;
        if ( !taken )
            break;
        added.name = baseName + "_" + CORE::UInt32ToString( suffix );
    }

    if ( ASSETCONVERTER::CAssetRigDocument::KindRetargeter == added.kind )
    {
        ResolveRigReference( added, "sourceIkRig", "sourceIkRigObject", resolver, report );
        ResolveRigReference( added, "targetIkRig", "targetIkRigObject", resolver, report );
        report.AddInfo( "unreal", added.name, "Retargeter: " + DescribeRetargeter( added.document ) );
    }
    else
    if ( ASSETCONVERTER::CAssetRigDocument::KindIkRig == added.kind )
        report.AddInfo( "unreal", added.name, "IK rig: " + DescribeIkRig( added.document ) );
    scene.m_rigDocuments.push_back( added );
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
