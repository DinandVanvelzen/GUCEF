/*
 *  AssetConverterLib: writes the rig documents of a scene as files of the intermediate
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CIKRIGDEFINITION_H
#include "gucefANIMATION_CIkRigDefinition.h"
#define GUCEF_ANIMATION_CIKRIGDEFINITION_H
#endif /* GUCEF_ANIMATION_CIKRIGDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#include "gucefANIMATION_CRetargeterDefinition.h"
#define GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#endif /* GUCEF_ANIMATION_CRETARGETERDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#include "gucefANIMATION_CRigProgramDefinition.h"
#define GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#include "AssetConverterLib_CAssetRigDocumentExporter.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#include "AssetConverterLib_CAssetAnimationExporter.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRigDocumentExporter::FolderSuffix = ".rigdocs";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ExporterSource = "RigDocuments";

/** The members of a retargeter that name an IK rig, with the member that names the object of the rig in its package */
class SReferenceMember
{
    public:

    const char* member;
    const char* objectMember;
};

const SReferenceMember RetargeterReferences[ 2 ] = { { "sourceIkRig", "sourceIkRigObject" }, { "targetIkRig", "targetIkRigObject" } };

/*-------------------------------------------------------------------------*/

CORE::CString
MakeCodecName( const CORE::CString& codecName )
{GUCEF_TRACE;

    return codecName.IsNULLOrEmpty() ? CORE::CString( "json" ) : codecName.Lowercase();
}

/*-------------------------------------------------------------------------*/

/**
 *  Gives the references of a retargeter the paths of the IK rig documents the conversion of the referenced assets writes. A
 *  reference without the member that names the object (an asset that is not in the pack) stays as the importer wrote it.
 */
void
RewriteRetargeterReferences( CAssetRigDocument& document, const CORE::CString& intermediateDir, const CORE::CString& codecName )
{GUCEF_TRACE;

    document.references.clear();
    for ( UInt32 r=0; r<2; ++r )
    {
        const CORE::CString assetPath = document.document.GetAttributeValue( RetargeterReferences[ r ].member ).AsString( CORE::CString::Empty, true );
        const CORE::CString object = document.document.GetAttributeValue( RetargeterReferences[ r ].objectMember ).AsString( CORE::CString::Empty, true );
        document.document.DelAttribute( RetargeterReferences[ r ].objectMember );
        if ( assetPath.IsNULLOrEmpty() || object.IsNULLOrEmpty() )
            continue;
        const CORE::CString predicted = CAssetRigDocumentExporter::PredictDocumentPath( intermediateDir, assetPath, CAssetRigDocument::KindIkRig, object, codecName );
        document.document.SetAttribute( RetargeterReferences[ r ].member, predicted );
        if ( document.references.end() == std::find( document.references.begin(), document.references.end(), predicted ) )
            document.references.push_back( predicted );
    }
}

/*-------------------------------------------------------------------------*/

/** Reads the document back through the class of its kind; empty problem when it is valid */
CORE::CString
Validate( const CAssetRigDocument& document )
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings settings;
    CORE::CString problem;
    if ( CAssetRigDocument::KindIkRig == document.kind )
    {
        ANIMATION::CIkRigDefinition rig;
        if ( !rig.Deserialize( document.document, settings ) )
            return "the document is no ik rig";
        rig.Validate( problem );
    }
    else
    if ( CAssetRigDocument::KindRetargeter == document.kind )
    {
        ANIMATION::CRetargeterDefinition retargeter;
        if ( !retargeter.Deserialize( document.document, settings ) )
            return "the document is no retargeter";
        retargeter.Validate( problem );
    }
    else
    {
        ANIMATION::CRigProgramDefinition program;
        if ( !program.Deserialize( document.document, settings ) )
            return "the document is no rig program";
        program.Validate( problem );
    }
    return problem;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAssetRigDocumentExporter::AppliesTo( const CAssetScene& scene )
{GUCEF_TRACE;

    return !scene.m_rigDocuments.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRigDocumentExporter::PredictDocumentPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& kind,
                                                const CORE::CString& documentName, const CORE::CString& codecName )
{GUCEF_TRACE;

    if ( !CAssetRigDocument::IsKnownKind( kind ) )
        return CORE::CString::Empty;
    const CORE::CString folder = CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + FolderSuffix;
    return CVfsPaths::Join( folder, CDataFileCodec::MakeFileName( CAssetAnimationExporter::MakeFileName( documentName, "rig0" ), kind, MakeCodecName( codecName ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CAssetRigDocumentExporter::Export( CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report,
                                   const CORE::CString& codecName )
{GUCEF_TRACE;

    const CORE::CString codec = MakeCodecName( codecName );
    bool success = true;
    CORE::CString::StringSet taken;
    for ( size_t d=0; d<scene.m_rigDocuments.size(); ++d )
    {
        CAssetRigDocument& document = scene.m_rigDocuments[ d ];
        const CORE::CString label = document.kind + " " + document.name;
        if ( !CAssetRigDocument::IsKnownKind( document.kind ) )
        {
            report.AddError( ExporterSource, label, "the rig document kind \"" + document.kind + "\" is not known" );
            success = false;
            continue;
        }
        if ( CAssetRigDocument::KindRetargeter == document.kind )
            RewriteRetargeterReferences( document, intermediateDir, codec );
        const CORE::CString problem = Validate( document );
        if ( !problem.IsNULLOrEmpty() )
        {
            report.AddError( ExporterSource, label, "the rig document is not valid: " + problem );
            success = false;
            continue;
        }
        const CORE::CString path = PredictDocumentPath( intermediateDir, assetPath, document.kind, document.name, codec );
        if ( !taken.insert( path.Lowercase() ).second )
        {
            report.AddError( ExporterSource, label, "the file " + path + " is the file of another rig document of the asset" );
            success = false;
            continue;
        }
        if ( !CDataFileCodec::Store( path, document.document ) )
        {
            report.AddError( ExporterSource, path, "the rig document cannot be written" );
            success = false;
            continue;
        }

        // the file must read back through the codec of its extension as the same document
        CORE::CDataNode readBack;
        CAssetRigDocument check;
        check.kind = document.kind;
        if ( !CDataFileCodec::Load( path, readBack ) )
        {
            report.AddError( ExporterSource, path, "the rig document file cannot be read back" );
            success = false;
            continue;
        }
        check.document = readBack;
        const CORE::CString readBackProblem = Validate( check );
        if ( !readBackProblem.IsNULLOrEmpty() )
        {
            report.AddError( ExporterSource, path, "the rig document file is not valid when read back: " + readBackProblem );
            success = false;
            continue;
        }
        report.AddOutputFile( path, document.references );
        document.exportedPath = path;
    }
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
