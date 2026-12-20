/*
 *  assetpluginGODOT: behavior trees of the Beehave addon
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

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTBEEHAVEREADER_H
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTBEEHAVEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H
#include "assetpluginGODOT_CGodotBehaviorReader.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTBEHAVIORREADER_H ? */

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
 *  Reads the behavior trees of the Beehave addon, whose tasks are nodes of a scene below a node with the script of the tree.
 *
 *  - the children of a node run in their order in the scene, which is the order of the sections of the file; a section of
 *    a node that is put between the nodes of an instanced scene has the number of its place ("index");
 *  - the class of a node is that of its script: one of the addon, found by the path of the file, or one of the project;
 *  - an instanced scene stands for its root node, with the nodes below it, and the instancing scene can change its properties;
 *  - the variables that a blackboard node starts with become keys; a tree names its blackboard node by a path;
 *  - the texts of the blackboard tasks are expressions: a literal and "get_value( "name" )" are understood, a node with
 *    another expression stays external.
 */
class GUCEF_ASSETPLUGIN_GODOT_EXPORT_CPP CGodotBeehaveReader : public CGodotBehaviorReader
{
    public:

    virtual ~CGodotBeehaveReader();

    /**
     *  Imports the trees of the scene, named after the file, with the name of the node of the tree behind it when that is not the root.
     *  @return the number of the trees
     */
    static UInt32 ImportTrees( CWork& work, const CORE::CString& name );

    protected:

    virtual BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr Convert( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual BEHAVETREE::CBehaviorTreeDecoratorDefinition ConvertCondition( const BEHAVETREE::CBehaveSourceNode& source ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< size_t >                                 TIndexVector;
    typedef GUCEF::map< CORE::CString, size_t >                     TPathMap;
    typedef std::pair< const CGodotDocument*, const CORE::CDataNode* >  TSourceSection;

    /** A node of the scene with the sections that describe it, the one that counts most last */
    class CSceneNode
    {
        public:

        CORE::CString name;
        GUCEF::vector< TSourceSection > sections;
        TIndexVector children;
        size_t parent;
        bool hasParent;
        bool isInstanced;       /**< from an instanced scene, whose file has the trees below the node */

        CSceneNode( void );
    };
    typedef GUCEF::vector< CSceneNode >     TSceneNodeVector;

    /** The nodes of a scene with those of the scenes it instances */
    class CScene
    {
        public:

        TSceneNodeVector nodes;
        GUCEF::vector< CGodotDocument* > documents;

        CScene( void );

        ~CScene();

        private:

        CScene( const CScene& src );              /**< not implemented: owns documents */
        CScene& operator=( const CScene& src );   /**< not implemented: owns documents */
    };

    CGodotBeehaveReader( CWork& work, BEHAVETREE::CBehaveTreeImport& result, const CScene& scene );

    static bool ReadScene( CWork& work, CScene& scene, const CGodotDocument& document, const UInt32 depth, TPathMap& paths, size_t& root );

    static const CORE::CDataNode* FindProperty( const CSceneNode& node, const CORE::CString& name, const CGodotDocument*& document );

    const CScript* GetNodeScript( const CSceneNode& node );

    static CORE::CString GetAddonClass( const CScript& script );

    bool IsTree( const CSceneNode& node );

    bool FindNode( const size_t from, const CORE::CString& path, size_t& found ) const;

    void ReadBlackboard( const size_t tree );

    BEHAVETREE::TBehaveSourceNodeNoLockPtr ReadNode( const size_t index, const UInt32 depth );

    bool ImportTree( const size_t tree );

    static bool ReadExpression( const CORE::CString& expression, BEHAVETREE::CBehaveSourceField& field );

    static CORE::CString GetKeyExpression( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& field );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertDecorator( const BEHAVETREE::CBehaveSourceNode& source );

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr ConvertComposite( const BEHAVETREE::CBehaveSourceNode& source );

    const CScene& m_scene;
    UInt32 m_readCount;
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

#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTBEEHAVEREADER_H ? */
