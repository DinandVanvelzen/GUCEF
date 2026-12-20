/*
 *  assetpluginGODOT: what the readers of behavior trees share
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

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H
#include "gucefBEHAVETREE_CBehaveSourceConverter.h"
#define GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H
#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTDOCUMENT_H
#include "assetpluginGODOT_CGodotDocument.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTDOCUMENT_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTDOCUMENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_MACROS_H
#include "assetpluginGODOT_macros.h"
#define GUCEF_ASSETPLUGIN_GODOT_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GODOT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the readers of the behavior tree addons for Godot share: the script classes of a pack with their base classes and
 *  descriptions, the properties of a section as properties of a source node, variables as blackboard keys, and the data
 *  objects of a finished tree. A reader makes CBehaveSourceNode objects and hands their root to ConvertToScene().
 */
class GUCEF_ASSETPLUGIN_GODOT_EXPORT_CPP CGodotBehaviorReader : public BEHAVETREE::CBehaveSourceConverter
{
    public:

    /** What the readers work on, the document is that of the asset */
    class GUCEF_ASSETPLUGIN_GODOT_EXPORT_CPP CWork
    {
        public:

        const CGodotDocument& document;
        ASSETCONVERTER::CAssetPackContext& context;
        ASSETCONVERTER::CAssetScene& scene;
        ASSETCONVERTER::CConversionReport& report;

        CWork( const CGodotDocument& sourceDocument, ASSETCONVERTER::CAssetPackContext& packContext, ASSETCONVERTER::CAssetScene& targetScene, ASSETCONVERTER::CConversionReport& targetReport );
    };

    static const char* const SourceName;    /**< "godot" */

    CGodotBehaviorReader( CWork& work, BEHAVETREE::CBehaveTreeImport& result );

    virtual ~CGodotBehaviorReader();

    protected:

    typedef GUCEF::vector< CORE::CString >  TStringVector;

    /** A script class of the pack, or what the name of its file tells when the pack does not have it */
    class GUCEF_ASSETPLUGIN_GODOT_EXPORT_CPP CScript
    {
        public:

        CORE::CString path;             /**< the path in the project, without its scheme */
        CORE::CString className;        /**< the declared name, else the name of the file */
        TStringVector baseClasses;      /**< the classes above it, the nearest first */
        BEHAVETREE::CBehaveTypeDescriptor type;
        bool isFound;

        CScript( void );

        /** Whether the class or a class above it has the name */
        bool IsKindOf( const char* name ) const;
    };

    CWork& GetWork( void );

    /** The script that the "script" property of a section names, NULL when it has none */
    const CScript* GetScript( const CGodotDocument& document, const CORE::CDataNode& section );

    const CScript* GetScript( const CORE::CString& referrer, const CORE::CString& path, const CORE::CString& uid, const UInt32 depth );

    /** Finds the file of an external resource and records the relation; false when the pack does not have it, the path is that of the project then */
    bool FindResource( const CGodotDocument& document, const CORE::CString& id, CORE::CString& type, CORE::CString& path, CORE::CString& assetPath );

    /** A value as a property: a number, a text, a vector, the path of a resource or composed data */
    BEHAVETREE::CBehaveSourceField MakeField( const CGodotDocument& document, const CORE::CString& name, const CORE::CDataNode& value, const UInt32 depth );

    /** A blackboard key for a variable of the type: a name as GDScript writes it */
    static BEHAVETREE::CBlackboardKeyDefinition MakeKey( const CORE::CString& name, const CORE::CString& typeName, const CORE::CVariant& initialValue );

    /** Adds the key with the type of the value of the property, unless the blackboard has it */
    void EnsureKey( const CORE::CString& name, const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& field );

    /** Sets the weight that a child has for a composite that picks its children by their weights */
    void SetChildWeight( const BEHAVETREE::TBehaveSourceNodeNoLockPtr& child, const Float32 weight );

    /** A composite whose children run in a random order, by their weights when these are used */
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr MakeRandomComposite( const BEHAVETREE::TBehaviorTreeNodeType nodeType, const BEHAVETREE::CBehaveSourceNode& source, const bool isWeighted );

    /** The child of the source node behind a wait of the length of the property */
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr MakeDelayed( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& field, const Float32 defaultValue );

    /** Remembers the script of a class that can stay external, its description goes to the type catalogue then */
    void AddClassScript( const CORE::CString& className, const CScript& script );

    /**
     *  Converts the tree, completes the documents and adds them to the scene: the tree, its blackboard and the descriptions
     *  of its external classes. What stays external and the notes go to the report.
     */
    bool ConvertToScene( const BEHAVETREE::CBehaveSourceNode& root, const CORE::CString& className );

    private:

    typedef GUCEF::map< CORE::CString, CScript >                                    TScriptMap;
    typedef GUCEF::map< CORE::CString, BEHAVETREE::CBehaveTypeDescriptor >          TTypeMap;
    typedef GUCEF::map< const BEHAVETREE::CBehaveSourceNode*, Float32 >             TWeightMap;

    CWork& m_work;
    TScriptMap m_scripts;
    TTypeMap m_types;
    TWeightMap m_weights;
    ASSETCONVERTER::CAssetReference::TReferenceVector m_references;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GODOT */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H ? */
