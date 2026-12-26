/*
 *  assetpluginUNREAL: MaterialParameterCollection assets as parameter collections of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#include "assetpluginUNREAL_CUnrealParameterCollectionConverter.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const CollectionClass = "MaterialParameterCollection";

/** The prefix of the collections of the engine itself (gucef:wind): they are not assets of the pack */
static const char* const EngineCollectionPrefix = "gucef:";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealParameterCollectionConverter::Read( CUnrealPackage& package                                   ,
                                           UInt32 exportIndex                                        ,
                                           ASSETCONVERTER::CAssetParameterCollection& collection     ,
                                           CORE::CString::StringVector& notes                        ,
                                           CORE::CString& problem                                    )
{GUCEF_TRACE;

    collection = ASSETCONVERTER::CAssetParameterCollection();
    if ( exportIndex >= package.GetExports().size() || CollectionClass != package.GetClassName( package.GetExports()[ exportIndex ] ) )
    {
        problem = "the export is not a MaterialParameterCollection";
        return false;
    }
    CUnrealArchiveReader reader;
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !package.OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, root, CollectionClass ) )
    {
        problem = "the properties of the MaterialParameterCollection cannot be read";
        return false;
    }
    collection.name = package.GetExportPath( exportIndex );

    const CORE::CDataNode* scalars = root.FindChild( "ScalarParameters" );
    for ( const CORE::CDataNode* entry = GUCEF_NULL != scalars ? scalars->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const CORE::CDataNode* name = entry->FindChild( "ParameterName" );
        if ( GUCEF_NULL == name || name->GetValue().AsString().IsNULLOrEmpty() )
        {
            notes.push_back( "a scalar parameter without a stored name is left out" );
            continue;
        }
        const CORE::CDataNode* value = entry->FindChild( "DefaultValue" );
        collection.SetScalar( name->GetValue().AsString(), GUCEF_NULL != value ? value->GetValue().AsFloat32( 0.0f, true ) : 0.0f );
    }
    const CORE::CDataNode* vectors = root.FindChild( "VectorParameters" );
    for ( const CORE::CDataNode* entry = GUCEF_NULL != vectors ? vectors->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const CORE::CDataNode* name = entry->FindChild( "ParameterName" );
        if ( GUCEF_NULL == name || name->GetValue().AsString().IsNULLOrEmpty() )
        {
            notes.push_back( "a vector parameter without a stored name is left out" );
            continue;
        }
        // the members of a FLinearColor as CUnrealNativeStructs names them; a value that is not stored is zero (ForceInitToZero)
        const CORE::CDataNode* value = entry->FindChild( "DefaultValue" );
        Float32 rgba[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        static const char* const members[] = { "r", "g", "b", "a" };
        for ( UInt32 c=0; GUCEF_NULL != value && c<4; ++c )
            rgba[ c ] = value->GetAttributeValue( members[ c ] ).AsFloat32( 0.0f, true );
        collection.SetVector( name->GetValue().AsString(), rgba );
    }
    if ( !collection.IsValid( problem ) )
        return false;
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealParameterCollectionConverter::FindCollection( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& objectPath )
{GUCEF_TRACE;

    for ( size_t c=0; c<scene.m_parameterCollections.size(); ++c )
        if ( scene.m_parameterCollections[ c ].name == objectPath )
            return (Int32) c;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealParameterCollectionConverter::AddToScene( CUnrealPackage& package                     ,
                                                 UInt32 exportIndex                          ,
                                                 ASSETCONVERTER::CAssetScene& scene          ,
                                                 ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    if ( exportIndex >= package.GetExports().size() )
        return -1;
    const CORE::CString objectPath = package.GetExportPath( exportIndex );
    const Int32 known = FindCollection( scene, objectPath );
    if ( known >= 0 )
        return known;

    ASSETCONVERTER::CAssetParameterCollection collection;
    CORE::CString::StringVector notes;
    CORE::CString problem;
    if ( !Read( package, exportIndex, collection, notes, problem ) )
    {
        report.AddWarning( "unreal", objectPath, "The parameter collection is not converted: " + problem );
        return -1;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        report.AddWarning( "unreal", objectPath, "Parameter collection: " + notes[ n ] );
    scene.m_parameterCollections.push_back( collection );
    report.AddInfo( "unreal", objectPath, "Parameter collection: " + CORE::UInt32ToString( (UInt32) collection.scalars.size() ) + " scalar(s), " +
                    CORE::UInt32ToString( (UInt32) collection.vectors.size() ) + " vector(s)" );
    return (Int32) scene.m_parameterCollections.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealParameterCollectionConverter::AddCollectionOfPath( const CORE::CString& objectPath               ,
                                                          const CUnrealObjectPathResolver& resolver     ,
                                                          ASSETCONVERTER::CAssetScene& scene            ,
                                                          ASSETCONVERTER::CConversionReport& report     )
{GUCEF_TRACE;

    if ( objectPath.IsNULLOrEmpty() )
        return -1;
    const Int32 known = FindCollection( scene, objectPath );
    if ( known >= 0 )
        return known;
    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
    {
        report.AddInfo( "unreal", objectPath, "The parameter collection is not in the pack: the graphs that read it keep the defaults of their entries" );
        return -1;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        report.AddWarning( "unreal", objectPath, "The package of the parameter collection cannot be read: " + package.GetError() );
        return -1;
    }
    for ( size_t e=0; e<package.GetExports().size(); ++e )
    {
        if ( package.GetExports()[ e ].outerIndex.IsNull() && CollectionClass == package.GetClassName( package.GetExports()[ e ] ) &&
             package.GetExportPath( (UInt32) e ) == objectPath )
            return AddToScene( package, (UInt32) e, scene, report );
    }
    report.AddWarning( "unreal", objectPath, "The package holds no MaterialParameterCollection of that object path" );
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealParameterCollectionConverter::AddCollectionsOfGraph( const ASSETCONVERTER::CAssetMaterialGraph& graph   ,
                                                            const CUnrealObjectPathResolver& resolver          ,
                                                            ASSETCONVERTER::CAssetScene& scene                 ,
                                                            ASSETCONVERTER::CConversionReport& report          )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* entry = graph.collections.GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const CORE::CString collection = entry->GetAttributeValueOrChildValueByName( "collection" ).AsString();
        if ( collection.IsNULLOrEmpty() || 0 == collection.HasSubstr( EngineCollectionPrefix ) )
            continue;
        AddCollectionOfPath( collection, resolver, scene, report );
    }
    return (UInt32) scene.m_parameterCollections.size();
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
