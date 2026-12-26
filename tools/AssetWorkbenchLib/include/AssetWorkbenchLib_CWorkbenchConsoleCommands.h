/*
 *  AssetWorkbenchLib: the commands of the developer console of the workbench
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCONSOLECOMMANDS_H
#define ASSETWORKBENCHLIB_CWORKBENCHCONSOLECOMMANDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#include "gucefGUI_CDeveloperConsoleForm.h"
#define GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#endif /* GUCEF_GUI_CDEVELOPERCONSOLEFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace ASSETCONVERTER { class CPackProjectOperationResult; } }

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The commands of the developer console of the workbench: what a person types in the console of gucefGUI (CDeveloperConsoleForm) is
 *  read here and given to the command of that name, whose answer goes to the output of the console.
 *
 *      help                                    the commands
 *      open <path>                             a folder, archive or file of the disk, or an asset of the VFS
 *      show-in-target <ogre | ogrenext> [<vfs path>]
 *                                              opens a window on the stage of a cook target that shows the asset (the asset that is shown
 *                                              without a path); several windows of either target can be open
 *      convert [pending | <pack id>]           converts the packs that wait for it (the default), or one pack of the primary store
 *      jobs                                    the jobs of the asset store service
 *      connect [host:port]                     connects to the remote asset store service (this computer has to be paired); the address of the settings by default
 *      pair <code>                             pairs this computer with the service with the one-time code of a pairing window of the server, then connects
 *      disconnect                              ends the connection to the remote store
 *      remote                                  the state of the connection to the remote store
 *      remote open-pack <vfs path>             opens a pack file of the VFS as a folder in place (the server opens a pack of the remote store)
 *      remote close-pack <vfs path>            ends the lease of the workbench on an open pack
 *      photo [take [<w>x<h>] [ss=<n>] [rig=<name>] [out=<folder>]]    takes a picture with the settings of the photobooth, with
 *                                              values for this picture only. For an animated photo also [motion=<kind>]
 *                                              [clip=<name>] [frames=<n>] [fps=<n>] [dirs=<n>] [sizes=<w>x<h>,...]
 *                                              [files=gupimg,atlas,contact]
 *      photo settings | export <file> | import <file> | folder | rigs
 *                                              prints, writes or reads the settings of the photobooth, shows its output folder in
 *                                              the file manager, lists the light rigs
 *      layout <name>                           puts the window in a layout: Browse, Review or Preview
 *      layout lint [on | off | report]         the layout lint of the GUI library (gui.lint, which the console has itself)
 *      pack [open <file> | save | undo | redo | view <table | tree | flow> | find <item> | link <item> [<vfs path>] | run <operation> [<arguments as JSON>]]
 *                                              the pack project that is open: tells its state, opens or saves one, shows a view, looks for the source of an
 *                                              item, links the asset that is shown to one, or runs an operation of the pack projects
 *      server [settings [open] | set <key> <value> | reset <key>]
 *                                              the run-time settings of the remote asset store service the workbench is connected to:
 *                                              lists them (or opens their page), changes one, or puts one back to its site value
 *
 *  A command that is not here is not an error of the console: the line stays in the output and other observers of the console see it.
 *  The commands of the session, the rig edits and the photos go through the automation facade (CWorkbenchAutomation), with
 *  the person at the workbench as their author.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchConsoleCommands : public CORE::CObserver
{
    public:

    /** The shell and the console that the commands work on; neither is owned, both have to be there as long as the commands */
    CWorkbenchConsoleCommands( CWorkbenchShell& shell, GUI::CDeveloperConsoleForm& console );

    virtual ~CWorkbenchConsoleCommands() GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetCommandCount( void ) const;

    /** The name and the usage of the command at the index, for example "open" and "open <path>" */
    CORE::CString GetCommandName( UInt32 index ) const;
    CORE::CString GetCommandUsage( UInt32 index ) const;

    /** Runs a command line as the console gives it; false for a command that is not one of these. The answer is in the output of the console */
    bool Run( const CORE::CString& commandLine );

    /** The automation facade the commands work through */
    CWorkbenchAutomation& GetAutomation( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchConsoleCommands > TEventCallback;
    typedef bool ( CWorkbenchConsoleCommands::*TCommandFunction )( const CORE::CString& argument );

    struct SCommand
    {
        const char* name;
        const char* usage;
        const char* description;
        TCommandFunction function;
    };

    void OnCommandEntered( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    bool CommandHelp( const CORE::CString& argument );
    bool CommandOpen( const CORE::CString& argument );
    bool CommandShowInTarget( const CORE::CString& argument );
    bool CommandConvert( const CORE::CString& argument );
    bool CommandJobs( const CORE::CString& argument );
    bool CommandConnect( const CORE::CString& argument );
    bool CommandPair( const CORE::CString& argument );
    bool CommandDisconnect( const CORE::CString& argument );
    bool CommandRemote( const CORE::CString& argument );
    bool CommandRemotePack( bool open, const CORE::CString& vfsPath );
    void OnPackFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStorageScanAnswered( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    bool CommandDownload( const CORE::CString& argument );
    bool CommandOffline( const CORE::CString& argument );
    bool CommandLayout( const CORE::CString& argument );
    bool CommandMode( const CORE::CString& argument );
    bool CommandCatalog( const CORE::CString& argument );
    bool CommandPresentation( const CORE::CString& argument );
    bool CommandReIndex( const CORE::CString& argument );
    bool CommandRedo( const CORE::CString& argument );
    bool CommandRedownload( const CORE::CString& argument );
    bool CommandRegen( const CORE::CString& argument );
    bool CommandReprocess( const CORE::CString& argument );
    bool CommandMigrateLayout( const CORE::CString& argument );
    bool RunReprocess( CWorkbenchReprocessActions::EReprocessAction action, const CORE::CString::StringVector& words, const char* usage );
    bool CommandBulk( const CORE::CString& argument );
    bool CommandResourceView( const CORE::CString& argument );
    bool CommandThumbnails( const CORE::CString& argument );
    bool CommandReduce( const CORE::CString& argument );
    bool CommandSurface( const CORE::CString& argument );
    bool CommandSource( const CORE::CString& argument );
    bool CommandConvertTarget( const CORE::CString& argument );
    bool CommandRig( const CORE::CString& argument );
    /** The verbs of "rig" that add and restructure bones; false when the verb is not one of them */
    /** The weight painting words of "rig" (paint, brush, bone, dab, stroke, heat, test, export, ...); false when the words are not one of them */
    bool CommandRigPaint( const CORE::CString::StringVector& words );
    bool CommandRigAuthoring( const CORE::CString::StringVector& words );
    bool CommandServer( const CORE::CString& argument );
    bool CommandPack( const CORE::CString& argument );
    bool RunPackOperation( const CORE::CString& operation, const CORE::CString& argumentsText );
    /** Writes the result of an operation of the pack projects as JSON; false when it failed */
    bool PrintPackResult( const ASSETCONVERTER::CPackProjectOperationResult& result );
    void OnPackOperationFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    /** The animation of the model: what plays, parameters, root motion, the rig mapping form, the clip library, the placeholder clips */
    bool CommandAnim( const CORE::CString& argument );
    bool CommandAnimMap( const CORE::CString::StringVector& words );
    bool CommandAnimLibrary( const CORE::CString::StringVector& words );
    bool CommandAnimClip( const CORE::CString::StringVector& words );
    bool CommandAnimClipTools( const CORE::CString& verb, const CORE::CString::StringVector& words );
    /** Writes a line to the console and to the log (scripts read the log) */
    void Say( const CORE::CString& line );
    bool CommandPhoto( const CORE::CString& argument );

    /** The changes of store assets that are not published, the history of an asset and making a revision current again */
    bool CommandChanges( const CORE::CString& argument );
    bool CommandHistory( const CORE::CString& argument );
    bool CommandRevision( const CORE::CString& argument );
    /** Follows the ends of the requests of the controller of the changes that the console started (once) */
    void FollowChanges( void );
    void OnChangesEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void PrintHistory( const CORE::CString& assetId );
    bool PhotoQueue( const CORE::CString& verb, const CORE::CString& paths );
    bool CommandImport( const CORE::CString& argument );
    bool CommandHarvest( const CORE::CString& argument );
    bool TakeConsolePhoto( const CORE::CString::StringVector& words );
    void OnPhotoTaken( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Follows the answers of the controller of the settings of the server (once per controller) */
    void FollowServerSettings( CServerSettingsController* controller );
    void PrintServerSettings( const CServerSettingsController& controller );
    void OnServerSettingsRead( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnServerSettingsOutcome( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnServerSettingsGone( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    static const SCommand* GetCommands( UInt32& count );

    CWorkbenchConsoleCommands( const CWorkbenchConsoleCommands& src );             /**< not implemented */
    CWorkbenchConsoleCommands& operator=( const CWorkbenchConsoleCommands& src );  /**< not implemented */

    private:

    CWorkbenchShell& m_shell;
    GUI::CDeveloperConsoleForm& m_console;
    CWorkbenchAutomation m_automation;
    CServerSettingsController* m_followedSettings;      /**< the controller whose answers are followed, not owned */
    bool m_followingPacks;                              /**< the answers of the pack opens and closes are printed */
    bool m_followingScans;                              /**< the answers to the requests of storage scans are printed */
    bool m_printSettings;                               /**< the next description of the settings goes to the console */
    UInt32 m_packOperation;                             /**< the operation on the pack project that the console started, 0 for none: its outcome is printed */
    bool m_photoStarted;                                /**< the console started the photo that is being taken: its outcome is printed */
    bool m_followingChanges;                            /**< the ends of the requests on the changes and revisions are followed */
    bool m_publishStarted;                              /**< the console started the publication that runs: its outcome is printed */
    CORE::CString m_historyAsked;                       /**< the asset whose history the console asked for */
    bool m_makeCurrentStarted;
    bool m_compareStarted;                              /**< the console started the comparison that runs: its text is printed */
    bool m_editStarted;                                 /**< the console started the edit from a revision that runs: its outcome is printed */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHCONSOLECOMMANDS_H ? */
