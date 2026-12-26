/*
 *  assetpluginUNREAL: Converts the foliage types, grass types and procedural foliage spawners of Unreal into placement rules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H
#include "assetpluginUNREAL_CUnrealFoliageConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H
#include "assetpluginUNREAL_CUnrealFoliageTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGETYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H
#include "assetpluginUNREAL_CUnrealFoliageActorReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGEACTORREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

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

static const char* const SourceName = "unreal";

/*-------------------------------------------------------------------------*/

/** Gives the notes of the reader to the report: by their prefix as warnings, approximations or information */
static void
ReportNotes( const CORE::CString::StringVector& notes, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString warning = CUnrealFoliageTypeReader::WarningPrefix;
    const CORE::CString approximation = CUnrealFoliageTypeReader::ApproximationPrefix;
    for ( size_t n=0; n<notes.size(); ++n )
    {
        if ( 0 == notes[ n ].HasSubstr( warning ) )
            report.AddWarning( SourceName, subject, notes[ n ].SubstrFromRange( warning.Length(), notes[ n ].Length() ) );
        else
        if ( 0 == notes[ n ].HasSubstr( approximation ) )
            report.AddApproximation( SourceName, subject, notes[ n ].SubstrFromRange( approximation.Length(), notes[ n ].Length() ) );
        else
            report.AddInfo( SourceName, subject, notes[ n ] );
    }
}

/*-------------------------------------------------------------------------*/

/** The text of the scale range of the first axis: "0.8-1.2" */
static CORE::CString
ScaleText( const ASSETCONVERTER::CAssetFoliageType& type )
{GUCEF_TRACE;

    return CORE::FloatToString( type.scaleMin[ 0 ] ) + "-" + CORE::FloatToString( type.scaleMax[ 0 ] );
}

/*-------------------------------------------------------------------------*/

/** What the engine cannot do with the placement rule yet, reported once per rule */
static void
ReportApproximations( const ASSETCONVERTER::CAssetFoliageType& type, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !type.collisionProfile.IsNULLOrEmpty() && "NoCollision" != type.collisionProfile )
        report.AddApproximation( SourceName, subject, "collision profile " + type.collisionProfile + " is kept as data" );
    if ( !type.includeLayers.empty() || !type.excludeLayers.empty() )
        report.AddApproximation( SourceName, subject, "landscape layer filters are kept as data" );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageConverter::AddFoliageTypeAsset( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver,
                                              ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
        return false;
    const CORE::CString subject = exports[ exportIndex ].objectName;
    const CORE::CString className = package.GetClassName( exports[ exportIndex ] );

    ASSETCONVERTER::CAssetFoliageType type;
    CORE::CString::StringVector notes;
    CORE::CString error;
    if ( !CUnrealFoliageTypeReader::ReadFoliageType( package, exportIndex, &resolver, type, notes, error ) )
    {
        report.AddError( SourceName, subject, error );
        return false;
    }
    ReportNotes( notes, subject, report );

    const UInt32 index = (UInt32) scene.m_foliageTypes.size();
    scene.m_foliageTypes.push_back( type );
    rootNode = scene.AddNode( subject );
    const CORE::CDataNode::TKeyValuePair* objectPath = type.extras.GetAttribute( "meshObjectPath" );
    const bool meshResolved = !type.mesh.IsNULLOrEmpty() && ( GUCEF_NULL == objectPath || objectPath->second.AsString() != type.mesh );
    if ( meshResolved )
        scene.m_nodes[ rootNode ].prefabInstance = type.mesh;
    scene.m_nodes[ rootNode ].extras.SetAttribute( "foliageType", (Int32) index );

    report.AddInfo( SourceName, subject, "foliage type: mesh " + ( type.mesh.IsNULLOrEmpty() ? CORE::CString( "none" ) : type.mesh ) + ", density " + CORE::FloatToString( type.density ) +
        " per square cm, scale " + ScaleText( type ) + ", cull " + CORE::FloatToString( type.cullEnd ) + " cm" );
    ReportApproximations( type, subject, report );
    if ( "FoliageType_Actor" == className )
        report.AddApproximation( SourceName, subject, "an actor foliage type places Blueprint actors: the class is kept as data, not converted" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageConverter::AddGrassTypeAsset( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver,
                                            ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
        return false;
    const CORE::CString subject = exports[ exportIndex ].objectName;

    ASSETCONVERTER::CAssetGrassType grass;
    CORE::CString::StringVector notes;
    CORE::CString error;
    if ( !CUnrealFoliageTypeReader::ReadGrassType( package, exportIndex, &resolver, grass, notes, error ) )
    {
        report.AddError( SourceName, subject, error );
        return false;
    }
    ReportNotes( notes, subject, report );

    const UInt32 index = (UInt32) scene.m_grassTypes.size();
    scene.m_grassTypes.push_back( grass );
    rootNode = scene.AddNode( subject );
    scene.m_nodes[ rootNode ].extras.SetAttribute( "grassType", (Int32) index );
    for ( size_t v=0; v<grass.varieties.size(); ++v )
    {
        const ASSETCONVERTER::CAssetFoliageType& variety = grass.varieties[ v ];
        const UInt32 child = scene.AddNode( variety.name, (Int32) rootNode );
        const CORE::CDataNode::TKeyValuePair* objectPath = variety.extras.GetAttribute( "meshObjectPath" );
        if ( !variety.mesh.IsNULLOrEmpty() && ( GUCEF_NULL == objectPath || objectPath->second.AsString() != variety.mesh ) )
            scene.m_nodes[ child ].prefabInstance = variety.mesh;
        ReportApproximations( variety, subject, report );
    }
    report.AddInfo( SourceName, subject, "grass type: " + CORE::UInt64ToString( grass.varieties.size() ) + " varieties" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealFoliageConverter::AddProceduralSpawnerAsset( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver,
                                                    ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
        return false;
    const CORE::CString subject = exports[ exportIndex ].objectName;

    CORE::CDataNode spawner( "proceduralFoliageSpawner", GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringVector notes;
    CORE::CString error;
    if ( !CUnrealFoliageTypeReader::ReadProceduralSpawner( package, exportIndex, &resolver, spawner, notes, error ) )
    {
        report.AddError( SourceName, subject, error );
        return false;
    }
    ReportNotes( notes, subject, report );

    // a scene holds one spawner under the plain name, the others under the name with their asset
    CORE::CString key = "proceduralFoliageSpawner";
    if ( GUCEF_NULL != scene.m_extras.FindChild( key ) )
        key += "_" + subject;
    CORE::CDataNode* stored = scene.m_extras.AddChild( spawner );
    stored->SetName( key );
    rootNode = scene.AddNode( subject );

    UInt32 typeCount = 0;
    const CORE::CDataNode* types = spawner.FindChild( "types" );
    if ( GUCEF_NULL != types )
        for ( const CORE::CDataNode* entry = types->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            const CORE::CDataNode::TKeyValuePair* path = entry->GetAttribute( "path" );
            if ( GUCEF_NULL == path )
                continue;
            CORE::CString vfsPath;
            resolver.ResolveReference( path->second.AsString(), ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true );
            ++typeCount;
        }
    report.AddInfo( SourceName, subject, "procedural foliage spawner: " + CORE::UInt32ToString( typeCount ) + " foliage types, tile size " + CORE::FloatToString( (Float32) spawner.GetAttributeValue( "tileSize" ).AsFloat32() ) + " cm" );
    report.AddApproximation( SourceName, subject, "the procedural simulation of the spawner is kept as data; the instances it places in a level are those the level baked" );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The object path of an object property, empty for "None" */
static CORE::CString
ObjectPathOf( const CUnrealObjectProperties& values, const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString objectPath = values.GetString( path );
    if ( "None" == objectPath || "0" == objectPath )
        objectPath.Clear();
    return objectPath;
}

/*-------------------------------------------------------------------------*/

/** The foliage type asset of an import: its type data, read from the package of the pack that holds it. False when it cannot be read */
static bool
ReadAssetFoliageType( const CORE::CString& vfsPath, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetFoliageType& type )
{GUCEF_TRACE;

    CUnrealPackage assetPackage;
    if ( !assetPackage.Open( vfsPath ) )
        return false;
    const CUnrealPackage::TExportVector& assetExports = assetPackage.GetExports();
    for ( size_t e=0; e<assetExports.size(); ++e )
    {
        const CORE::CString className = assetPackage.GetClassName( assetExports[ e ] );
        if ( !assetExports[ e ].outerIndex.IsNull() || 0 != className.HasSubstr( "FoliageType_" ) )
            continue;
        CORE::CString::StringVector notes;
        CORE::CString error;
        return CUnrealFoliageTypeReader::ReadFoliageType( assetPackage, (UInt32) e, &resolver, type, notes, error );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealFoliageConverter::AddFoliageActor( CUnrealPackage& package, UInt32 foliageActorExport, const CUnrealObjectPathResolver& resolver,
                                          CUnrealExportPropertyCache& properties, UInt32 parentNode,
                                          ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    const CORE::CString subject = foliageActorExport < exports.size() ? exports[ foliageActorExport ].objectName : CORE::CString( "InstancedFoliageActor" );

    CUnrealFoliageActorReader reader;
    if ( !reader.Read( package, foliageActorExport ) )
    {
        report.AddError( SourceName, subject, "Class InstancedFoliageActor: " + reader.GetError() );
        return 0;
    }
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( SourceName, subject, reader.GetNotes()[ n ] );

    UInt32 batches = 0;
    UInt32 instanceCount = 0;
    UInt32 deletedCount = 0;
    UInt32 emptyInfos = 0;
    const GUCEF::vector< CUnrealFoliageActorReader::SInfo >& infos = reader.GetInfos();
    for ( size_t i=0; i<infos.size(); ++i )
    {
        const CUnrealFoliageActorReader::SInfo& info = infos[ i ];
        deletedCount += info.deleted;
        if ( 1 != info.implType )
        {
            CORE::CString typeName = info.foliageType < 0 ? package.GetObjectName( CUnrealPackageIndex( info.foliageType ) ) : CORE::CString( "a foliage type" );
            report.AddSkipped( SourceName, subject, "foliage of actors: the instances of " + typeName + " are placed actors, converted with the level" );
            continue;
        }
        if ( info.instances.empty() )
        {
            ++emptyInfos;
            continue;
        }

        // the foliage type: an export is a type of the level, an import an asset of the pack
        ASSETCONVERTER::CAssetFoliageType type;
        bool haveType = false;
        Int32 typeIndex = -1;
        CORE::CString typeName;
        CORE::CString typePath;
        CORE::CString assetVfsPath;
        if ( info.foliageType > 0 && (size_t) info.foliageType <= exports.size() )
        {
            const UInt32 typeExport = (UInt32) info.foliageType - 1;
            typeName = exports[ typeExport ].objectName;
            typePath = package.GetExportPath( typeExport );
            const CORE::CDataNode* typeRoot = properties.Get( package, (Int32) typeExport );
            if ( GUCEF_NULL == typeRoot )
            {
                report.AddWarning( SourceName, subject, "The properties of the foliage type " + typeName + " cannot be read: " + properties.GetError() );
                continue;
            }
            CORE::CString::StringVector typeNotes;
            if ( CUnrealFoliageTypeReader::FromProperties( CUnrealObjectProperties( *typeRoot ), package.GetClassName( exports[ typeExport ] ), typeName, &resolver, type, typeNotes ) )
            {
                ReportNotes( typeNotes, typeName, report );
                haveType = true;
                typeIndex = (Int32) scene.m_foliageTypes.size();
                scene.m_foliageTypes.push_back( type );
            }
        }
        else
        if ( info.foliageType < 0 )
        {
            const CUnrealPackageIndex typeReference( info.foliageType );
            typeName = package.GetObjectName( typeReference );
            typePath = package.GetImportPath( typeReference.ToImportIndex() );
            if ( resolver.ResolveReference( typePath, ASSETCONVERTER::CAssetReference::KindDependsOn, assetVfsPath, false ) )
                typePath = assetVfsPath;
        }
        else
        {
            report.AddWarning( SourceName, subject, "A foliage info has no foliage type: its " + CORE::UInt64ToString( info.instances.size() ) + " instances are left out" );
            continue;
        }

        // the component states the mesh, the materials and the distances; what it leaves out comes from the type
        CORE::CString componentName;
        const CORE::CDataNode* componentRoot = GUCEF_NULL;
        if ( info.component > 0 && (size_t) info.component <= exports.size() )
        {
            componentName = exports[ (size_t) info.component - 1 ].objectName;
            componentRoot = properties.Get( package, info.component - 1 );
            if ( GUCEF_NULL == componentRoot )
                report.AddWarning( SourceName, subject, "The properties of the foliage component " + componentName + " cannot be read: " + properties.GetError() );
        }
        const CORE::CDataNode emptyNode( "empty" );
        const CUnrealObjectProperties values( GUCEF_NULL != componentRoot ? *componentRoot : emptyNode );

        // an asset type in the pack: its values stand in for what the component leaves out
        if ( !haveType && !assetVfsPath.IsNULLOrEmpty() )
            haveType = ReadAssetFoliageType( assetVfsPath, resolver, type );

        CORE::CString meshObjectPath = ObjectPathOf( values, "StaticMesh" );
        CORE::CString source;
        if ( !meshObjectPath.IsNULLOrEmpty() )
        {
            CORE::CString vfsPath;
            source = resolver.ResolveReference( meshObjectPath, ASSETCONVERTER::CAssetReference::KindUsesMesh, vfsPath, false ) ? vfsPath : meshObjectPath;
        }
        else
        {
            if ( haveType )
            {
                source = type.mesh;
                const CORE::CDataNode::TKeyValuePair* objectPath = type.extras.GetAttribute( "meshObjectPath" );
                if ( GUCEF_NULL != objectPath )
                    meshObjectPath = objectPath->second.AsString();
            }
        }
        if ( source.IsNULLOrEmpty() )
            report.AddWarning( SourceName, typeName, "The foliage type " + typeName + " has no mesh that can be found: its " + CORE::UInt64ToString( info.instances.size() ) + " instances are kept without a mesh" );

        ASSETCONVERTER::CAssetInstanceBatch batch;
        batch.name = typeName;
        batch.source = source;
        batch.foliageType = typeIndex;
        const UInt32 materialCount = values.GetCount( "OverrideMaterials" );
        bool anyMaterial = false;
        for ( UInt32 m=0; m<materialCount; ++m )
        {
            CORE::CString materialPath = ObjectPathOf( values, "OverrideMaterials/" + CORE::UInt32ToString( m ) );
            CORE::CString materialVfs;
            if ( !materialPath.IsNULLOrEmpty() && resolver.ResolveReference( materialPath, ASSETCONVERTER::CAssetReference::KindUsesMaterial, materialVfs, true ) )
                materialPath = materialVfs;
            anyMaterial = anyMaterial || !materialPath.IsNULLOrEmpty();
            batch.overrideMaterials.push_back( materialPath );
        }
        if ( !anyMaterial )
        {
            batch.overrideMaterials.clear();
            if ( haveType )
                batch.overrideMaterials = type.overrideMaterials;
        }
        batch.cullStart = values.Has( "InstanceStartCullDistance" ) ? (Float32) values.GetDouble( "InstanceStartCullDistance", 0.0 ) : ( haveType ? type.cullStart : 0.0f );
        batch.cullEnd = values.Has( "InstanceEndCullDistance" ) ? (Float32) values.GetDouble( "InstanceEndCullDistance", 0.0 ) : ( haveType ? type.cullEnd : 0.0f );
        batch.windDisableDistance = values.Has( "WorldPositionOffsetDisableDistance" ) ? (Float32) values.GetDouble( "WorldPositionOffsetDisableDistance", 0.0 ) : ( haveType ? type.windDisableDistance : 0.0f );
        if ( values.Has( "CastShadow" ) || values.Has( "bCastDynamicShadow" ) )
            batch.castShadows = values.GetBool( "CastShadow", true ) && values.GetBool( "bCastDynamicShadow", true );
        else
            batch.castShadows = haveType ? type.castShadows : true;

        batch.transforms.reserve( info.instances.size() * ASSETCONVERTER::CAssetInstanceBatch::FloatsPerInstance );
        UInt32 procedural = 0;
        for ( size_t n=0; n<info.instances.size(); ++n )
        {
            const CUnrealFoliageActorReader::SInstance& instance = info.instances[ n ];
            Float64 quat[ 4 ];
            CUnrealTransformMath::RotatorToQuat( instance.rotation[ 0 ], instance.rotation[ 1 ], instance.rotation[ 2 ], quat );
            for ( UInt32 a=0; a<3; ++a )
                batch.transforms.push_back( (Float32) instance.location[ a ] );
            for ( UInt32 a=0; a<4; ++a )
                batch.transforms.push_back( (Float32) quat[ a ] );
            for ( UInt32 a=0; a<3; ++a )
                batch.transforms.push_back( instance.scale[ a ] );
            if ( instance.procedural )
                ++procedural;
        }
        batch.extras.SetAttribute( "procedural", procedural );
        batch.extras.SetAttribute( "deleted", info.deleted );
        if ( !componentName.IsNULLOrEmpty() )
            batch.extras.SetAttribute( "component", componentName );
        batch.extras.SetAttribute( "foliageType", typePath );
        if ( !meshObjectPath.IsNULLOrEmpty() )
            batch.extras.SetAttribute( "staticMesh", meshObjectPath );

        batch.node = scene.AddNode( "Foliage/" + typeName, (Int32) parentNode );
        instanceCount += batch.GetInstanceCount();
        scene.m_instanceBatches.push_back( batch );
        ++batches;
    }

    report.AddInfo( SourceName, subject, "Class InstancedFoliageActor: " + CORE::UInt32ToString( batches ) + " foliage types, " + CORE::UInt32ToString( instanceCount ) + " instances" +
        ( deletedCount > 0 ? ", " + CORE::UInt32ToString( deletedCount ) + " deleted instances left out" : CORE::CString() ) +
        ( emptyInfos > 0 ? ", " + CORE::UInt32ToString( emptyInfos ) + " foliage types without instances" : CORE::CString() ) );
    return batches;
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
