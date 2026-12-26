/*
 *  AssetWorkbenchLib: the help of the workbench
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetWorkbenchLib_CWorkbenchHelp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchHelp::TopicOverview = "workbench.overview";
const CORE::CString CWorkbenchHelp::TopicOpening = "workbench.opening";
const CORE::CString CWorkbenchHelp::TopicViews = "workbench.views";
const CORE::CString CWorkbenchHelp::TopicImporting = "workbench.importing";
const CORE::CString CWorkbenchHelp::TopicSettings = "workbench.settings";
const CORE::CString CWorkbenchHelp::TopicConsole = "workbench.console";
const CORE::CString CWorkbenchHelp::TopicShortcuts = "workbench.shortcuts";
const CORE::CString CWorkbenchHelp::TopicPhotobooth = "workbench.photobooth";
const CORE::CString CWorkbenchHelp::TopicModes = "workbench.modes";
const CORE::CString CWorkbenchHelp::TopicCatalog = "workbench.catalog";
const CORE::CString CWorkbenchHelp::TopicAnimator = "workbench.animator";
const CORE::CString CWorkbenchHelp::TopicRigging = "workbench.rigging";
const CORE::CString CWorkbenchHelp::TopicPackDesigner = "workbench.packdesigner";

// The documents, in the markup of CHelpMarkupParser: one place to read and review the help of the workbench
namespace {

const char* const g_document_overview =
    "@id workbench.overview\n"
    "@title The asset workbench\n"
    "@group Workbench\n"
    "@brief The workbench opens folders, archives and packs of assets, shows their models, textures, materials and scenes, and keeps a catalogue of the packs you add.\n"
    "@seealso workbench.modes, workbench.catalog, workbench.importing, workbench.photobooth, workbench.animator, workbench.rigging, workbench.packdesigner, workbench.opening, workbench.views, workbench.settings, workbench.shortcuts\n"
    "@version 1\n"
    "\n"
    "# What it is for\n"
    "The workbench is a viewer and a catalogue for asset packs. You open a folder, an archive or a single file, look at what is in it in 3D, as a picture or as a material, and decide what to keep.\n"
    "\n"
    "# The window\n"
    "The window has modes, one for each kind of work ([[workbench.modes]]): the Asset Catalog (Ctrl+1) to find and look at assets, Import and Conversion (Ctrl+2) to get assets from the stores and convert them, Photobooth (Ctrl+3) to take pictures, Animator (Ctrl+4) for clips and motion, Rigging (Ctrl+5) for the skeleton and the skin weights, Effects (Ctrl+6) to see effects play, and the Pack Designer (Ctrl+7) to put assets together into packs. A mode that needs something the engine of the window does not have is left out, and the ones after it move up.\n"
    "- Top: the menus (File, Edit, View, Mode, the menu of the mode, Help), the tabs of the modes and the asset that is open; a click on it lists the assets opened lately.\n"
    "- Bottom: the status strip with what takes time, the jobs that need attention, the remote store and the count of new warnings and errors; a click on a cell opens its page.\n"
    "- The drawer above the status strip, closed until you open it: Messages (the report with the warnings and errors that were found, Ctrl+M) and Jobs (the jobs of the store, downloads included, and the jobs overview, Ctrl+J).\n"
    "\n"
    "# Where to start\n"
    "Choose File and Open folder, Open archive or pack, or Open file, or use the buttons at the top of the Catalog ([[workbench.opening]]). Press F1 at any place for the help of that place, and Ctrl+, for the settings ([[workbench.settings]]).\n"
    "\n"
    "> Nothing is changed in the folders and archives that you open: the workbench only reads them.\n";

const char* const g_document_opening =
    "@id workbench.opening\n"
    "@title Opening assets\n"
    "@group Workbench\n"
    "@brief Open a folder, an archive or pack, or a file from the content tab; the places you opened lately are listed to open again.\n"
    "@seealso workbench.views, workbench.shortcuts\n"
    "@version 1\n"
    "\n"
    "# The ways to open\n"
    "Open folder :: browses a folder of this computer or of the virtual file system (Ctrl+Shift+O).\n"
    "Open archive or pack :: browses a zip, 7z, rar or tar archive, a Unity package or a similar pack as if it was a folder.\n"
    "Open file :: shows a model, a scene or a picture, and browses an archive (Ctrl+O).\n"
    "\n"
    "# What happens then\n"
    "A folder, an archive or a pack is mounted and shown in the VFS root of the content browser. A file is shown in the view that suits it: a model in the 3D view, a picture in the picture tab, a material as a sphere. While something is opening the activity indicator at the bottom right shows its name, with a button to cancel it.\n"
    "\n"
    "# What a pack shows\n"
    "A pack that is recognised (a MetaHuman package, a Unity package or project, a Godot project, an Unreal project, a pack of models) shows what it is as soon as it is opened. A character opens on its portrait, an effect pack plays the first effect in the four view layout, a pack with a scene of its own (the demo, sample or main scene) shows that scene, and other packs show a showcase: their models in a grid grouped by folder, with their names; a click on the ground at a model selects it and the inspector says which it is. The View menu and the Present list of the 3D view choose another presentation, and Default puts back the one of the pack; the choice is remembered for the pack. The first 48 models are loaded; View, Presentation: load more models loads more. Settings, General, Show a presentation when a pack is opened, switches this off: a pack is then only mounted and listed, and the double click on its root in the content browser still shows the presentation. The command line has --no-presentation and --presentation.\n"
    "\n"
    "# The resource view\n"
    "The content browser has a switch, Files or Resources. Resources groups what is in the pack by function instead of by folder: Scenes, Characters, Static models, Animations, Visual effects, Materials, Textures and images, Audio, Prefabs, Shaders, Fonts and Other, each with a count, then the sub-groups inside it (the folders of the pack and the usual prefixes of the names, such as buildings, props and vehicles). Selecting a resource shows it where it is in the pack, and the inspector says its group and its path in the pack. A double click opens it; a double click on a group opens the presentation of that group. The filter line searches the whole pack, not only the folder that is open. The files that are no content (metadata, caches, previews of the export) are not listed. The index behind the view is made once, in the background, and kept; the View menu, Re-index pack, and the command reindex make it again. Settings, General, Open packs in the resource view, decides which view a pack that is opened starts in. The command line has --resource-view and --files-view.\n"
    "\n"
    "# Automatic thumbnails\n"
    "When a pack or a model has no thumbnail of its own and the render of its presentation is worthwhile, the render is kept as the thumbnail for the next time. A thumbnail of the content itself always comes first. Settings, General, Create automatic thumbnails switches this off, and Clear automatic thumbnails deletes them; the command thumbnails does the same in the developer console.\n"
    "\n"
    "# The content browser\n"
    "The content browser has two roots: Local files, the file system of this computer, and VFS, the folders and packs that are mounted. Select a file to see its properties in the inspector, double click to open it. The files of this computer are listed with their type, size and date, the mounts show thumbnails when they can be made.\n"
    "\n"
    "# Places opened lately\n"
    "The list next to the buttons holds the places you opened lately; choose one to open it again.\n";

const char* const g_document_views =
    "@id workbench.views\n"
    "@title Views and layouts\n"
    "@group Workbench\n"
    "@brief The 3D view with its view presets and the four views layout, the picture and UV tabs, and the panels of a mode with F9, F10 and F11.\n"
    "@seealso workbench.opening, workbench.shortcuts\n"
    "@version 1\n"
    "\n"
    "# The views\n"
    "- 3D: models, scenes, skeletons and particles, with the time line below it for animation clips.\n"
    "- Image or Texture: a picture, or the data a texture holds.\n"
    "- UV layout: the texture coordinates of the sub mesh that is selected.\n"
    "\n"
    "# View presets\n"
    "The view list of the 3D view holds Frame, Front, Side, Top, Three quarter and Four views. Frame fits the whole asset in view. The fixed views look at the asset from one side. Four views shows the fixed views next to each other. When you move the camera yourself the list says Custom. With the 3D view in focus the keys F and 1 to 4 choose Frame, Front, Side, Top and Three quarter.\n"
    "\n"
    "# Skeletons\n"
    "A model with a skeleton has the Skeleton list in the tool bar of the 3D view. Off hides the joints and bones. On shows them where the model does not hide them. X-ray shows them through the model. Joints also lets a click select a joint: Shift adds a joint to the selection, Ctrl adds or removes one, a click on nothing clears it, and Tab switches the Joints mode on and off. A selected joint is orange with a ring and its name, the joint under the pointer is yellow, and a grey joint moves no vertex.\n"
    "- The Scene tab shows the bone tree under Skeleton: a folder per joint, with the joint itself as a file in it. Selecting there selects in the view.\n"
    "- The inspector shows the Joint page of the selected joint first: its parent, children, length, the vertices it moves and its pose and bind transforms. Its Skeleton section sets the names (none, selected, all) and the size of the joints.\n"
    "# Moving joints\n"
    "The Skeleton list of the tool bar has two choices that move the joints of the model in 3D: Pose and Bind (also in the Rig menu). Pick one, then click a joint: a gizmo is on it. Drag an arrow to move it, a ring to turn it. W moves, E turns, Q hides the gizmo, X switches between the axes of the joint and those of the world, Ctrl snaps (0.01 and 15 degrees), Esc cancels a drag.\n"
    "- Pose tests the skinning: the mesh bends with the joint and the children follow. Nothing is saved; Rig, Reset pose puts every joint back.\n"
    "- Bind changes the rig: the joint moves inside the mesh, the mesh stays and the children keep their place. The gizmo is orange and the bar at the bottom of the view says Editing bind pose. Every move is a rig edit: Ctrl+Z undoes it, Ctrl+Y redoes it, Ctrl+S saves the rig edits. The bar shows the number of changes and a * while they are not saved; switching the Skeleton list to another choice or opening something else asks first.\n"
    "- The Joint page of the inspector can be typed into: the pose position and rotation in Pose, the bind position, rotation and model position in Bind (x, y, z; rotations in degrees).\n"
    "- The rig edits are saved in a rig edit document. For a model of a pack it is beside the .conversion.json of the model in the intermediate of the pack; for a model outside a pack it is in the rig edit folder of the workbench cache: the RigEdit section of the inspector says where. They change the cooked model only through a conversion: Rig, Apply and cook saves them and converts the model with them, then shows the result.\n"
    "- In the developer console: rig edit pose|bind|off, rig move, rig rotate, rig place, rig reset, rig undo, rig redo, rig save, rig discard, rig cook, rig where <joint>, rig edits.\n"
    "\n"
    "# Painting skin weights\n"
    "Choose Paint in the Skeleton list of the tool bar (also Rig, Paint skin weights, or Ctrl+Shift+P). The model shows a heat map of how much the painted bone moves it: blue is none, red is all, with a line at every tenth; the legend is at the bottom left. A panel at the right holds the brush.\n"
    "- Pick the bone in the panel or in the bone tree; with no bone yet a click on the model picks the bone that owns that spot, and B does the same under the pointer.\n"
    "- Drag on the model to paint. Drag beside it, or with Alt, to orbit. Shift smooths, Ctrl subtracts. [ and ] (or Ctrl+wheel) size the brush, Shift with them (or Shift+wheel) sets the strength, M changes the mode, Esc drops the stroke under way or ends painting.\n"
    "- Ctrl+Z undoes a stroke, Ctrl+Y redoes it, Ctrl+S saves. Merge strokes on save writes strokes that follow one another as one set of weights.\n"
    "- Test the deformation bends, twists or stretches the bone or the chain below it, to see how the mesh follows; Reset pose puts it back. Nothing of it is saved.\n"
    "- Apply and cook converts the model with the painted weights and shows the result. Export rigged glTF writes the model with its skeleton and weights into a folder you choose.\n"
    "- The Display list has Bone weights (the heat map of the selected joints) and Main bone (every vertex in the colour of its strongest bone) for any skinned model.\n"
    "- In the developer console: rig paint on|off, rig brush, rig bone, rig dab, rig stroke, rig weight, rig heat, rig test, rig compact, rig export <folder>, rig stats.\n"
    "\n"
    "# Layouts\n"
    "Every mode has its own layout, kept per size class of the window (compact, standard, wide).\n"
    "- F9 folds the left panel of the mode away or brings it back.\n"
    "- F10 does the same for the right panel.\n"
    "- F11 is the focus view: both sides fold and the view has almost the whole width; F11 again brings them back.\n"
    "- Shift+F11 puts the layout of the mode back to its default.\n"
    "Drag the splitters between the parts to your own sizes; the workbench keeps the layout of each mode for the next start.\n";

const char* const g_document_importing =
    "@id workbench.importing\n"
    "@title Importing and conversion\n"
    "@group Workbench\n"
    "@brief The sources tab: the primary store with its catalogue and conversion of packs, and the online stores with their sign in, library and downloads.\n"
    "@seealso workbench.settings\n"
    "@version 1\n"
    "\n"
    "# The primary store\n"
    "The primary store is the catalogue of the packs you keep. Add a folder or an archive to it, search it, and open the assets of a result. A pack that has to be converted (conversion pending) is converted with Convert, one pack or every pack that is waiting, as a transfer of the queue. Packs of Unreal projects are listed and browsed, an import of them is not built yet.\n"
    "\n"
    "# The online stores\n"
    "An online store shows the library of your account when you are signed in. Select an item, choose a format and press Import to download it into the download folder, or Add to primary store to download it and ingest it. Downloads are in the transfer queue below, where they can be paused and cancelled.\n"
    "\n"
    "# Sign in\n"
    "Press Sign in at the store. The sign in method depends on the store. Passwords that you let the workbench save are kept in the keyring, which is locked with a code of your own; sessions and passwords are never in the settings or in the log. Sign in settings shows the state of the keyring and the saved credentials of the store.\n"
    "\n"
    "# Jobs\n"
    "Choose Jobs and Jobs overview for the jobs page: every job of the asset store service (in client mode those of the server, which go on when the workbench is closed) and every long operation of the workbench itself, with its kind, scope, state, progress, times, duration and result. Show and Kind filter the list, Finished is the history. Cancel, Resume (a cancelled or failed run goes on where it stopped), Retry failed (only the assets that failed), Remove, Report (the result per asset) and Open result work on the selected job. The summary at the bottom right counts the running, queued and failed jobs and opens the page.\n"
    "\n"
    "# Bulk conversion\n"
    "Choose Jobs and Bulk conversion for a panel that converts a scope (the selection, a folder, a pack, a group of the resource view or the packs of a saved search) to the intermediate glTF with its sidecar and to the Ogre runtime files. Press Plan first: it lists what would be done per asset with the reason, and refuses a pack whose licence does not allow it. Start makes a job of the service. Templates keep the settings under a name.\n"
    "\n"
    "# Doing a step again\n"
    "Choose Jobs and then Re-index, Re-analyse, Re-import, Re-convert or Re-thumbnail to redo that step of the work on the pack in the resource view or the pack selected in the sources tab, as a job. Work that is done is kept and used until you ask for it again.\n"
    "\n"
    "# No store installed\n"
    "The workbench has no online store of its own: the store plugins are separate. Set the folder with the plugins in Settings, Sources, and restart the workbench.\n";

const char* const g_document_settings =
    "@id workbench.settings\n"
    "@title Settings\n"
    "@group Workbench\n"
    "@brief General, Video, Audio, Input, Authentication, Sources and Remote store: open them with Ctrl+, or from the File menu; OK and Apply keep them for the next start.\n"
    "@seealso workbench.shortcuts, workbench.console, workbench.importing\n"
    "@version 1\n"
    "\n"
    "# Opening\n"
    "Choose File and Settings, or press Ctrl+, (the key can be changed on the Input page). OK applies and closes, Apply applies and stays, Cancel and Escape put everything back.\n"
    "\n"
    "# The pages\n"
    "General :: the log in a console window, the developer console and the log of what you do, whether a pack that is opened shows its presentation, and the automatic thumbnails.\n"
    "Video :: the renderer (OpenGL or Vulkan), the resolution, full screen and vertical sync. A new renderer is used the next time the workbench starts.\n"
    "Audio :: the audio driver, device and volumes.\n"
    "Input :: the keys of the workbench; select an action, press Change and then the key. A key that another action has is refused. Reset puts the key back that came with the workbench.\n"
    "Authentication :: the keyring that protects the saved passwords of the online stores: set it up, unlock, lock and change the code, and the sign in settings of each store.\n"
    "Sources :: the online stores: whether a store is on, how it signs in, the state of the keyring, Sign in and Test connection, and the folder with the store plugins.\n"
    "Remote store :: the asset store service of a server (the k3s service): the stores found on the network, its address, the pairing code and the Pair button, Connect and Disconnect, and what the service is. When it is connected the sources tab, the search, the details, the jobs and the downloads work on that service.\n"
    "\n"
    "# Where they are kept\n"
    "The settings are in the settings file of the workbench in your user folder. Credentials are not: they are only in the keyring.\n";

const char* const g_document_shortcuts =
    "@id workbench.shortcuts\n"
    "@title Keyboard shortcuts\n"
    "@group Workbench\n"
    "@brief The keys of the workbench and what they do; change them in Settings, Input.\n"
    "@seealso workbench.settings, workbench.views\n"
    "@version 1\n"
    "\n"
    "# Keys\n"
    "The list of keys is made from the key bindings that are in effect.\n";

const char* const g_document_console =
    "@id workbench.console\n"
    "@title The developer console\n"
    "@group Workbench\n"
    "@brief A console that drops down over the window on the ` key (the key left of 1) or from the View menu, for commands of the workbench.\n"
    "@seealso workbench.settings\n"
    "@version 1\n"
    "\n"
    "# Opening\n"
    "Press the ` key, the key left of 1, or choose View and Developer console. The key does nothing while you type in a text field. Turn the console off or change its key in Settings, General and Input.\n"
    "\n"
    "# Commands\n"
    "help :: lists the commands.\n"
    "open <path> :: opens a folder, archive or file of this computer, or an asset of the VFS.\n"
    "convert [pending | <pack id>] :: converts a pack of the primary store, or every pack that is waiting.\n"
    "jobs [open | all | active | running | queued | failed | done | cancelled | finished] [kind] :: lists the jobs of the asset store service and of the workbench, or opens the jobs page.\n"
    "connect [host:port] :: connects to the remote asset store service (this computer has to be paired); without an address the address of the settings is used.\n"
    "pair <code> :: pairs this computer with the service at the address of the settings with the one-time code of a pairing window of the server, then connects. The code stays in the console output: it is good once.\n"
    "disconnect :: ends the connection; the workbench uses the store of this computer again.\n"
    "remote :: tells the state of the connection to the remote store.\n"
    "redo <reindex | reanalyse | reimport | reconvert | rethumbnail> :: does a step of the work on a pack again, as a job.\n"
    "bulk [open | plan <pack id> | start <pack id>] :: opens the bulk conversion panel, or plans or starts the conversion of a pack as a job.\n"    "layout <Browse | Review | Preview> :: puts the window in a layout.\n"
    "layout lint [on | off | report] :: switches the layout debug overlay of the window, or lists what the layout lint found.\n"
    "gui.lint [on | off | overlay | log | report] :: the same lint, as the GUI library has it.\n"
    "photo [take [<width>x<height>] [ss=<1|2|4>] [rig=<name>] [out=<folder>] [motion=<kind>] [clip=<name>] [frames=<n>] [fps=<n>] [dirs=<n>] [sizes=<w>x<h>,...] [files=gupimg,atlas,contact]] :: takes a picture or an animation ([[workbench.photobooth]]).\n"
    "photo settings | export <file> | import <file> | folder | rigs :: prints, writes or reads the settings of the photobooth, shows its output folder, lists the light rigs.\n";

const char* const g_document_photobooth =
    "@id workbench.photobooth\n"
    "@title The photobooth\n"
    "@group Workbench\n"
    "@brief Take pictures of a model: a background colour or picture or a transparent background, lights, the framing of the view, and files in a folder you choose (Ctrl+F12, F12).\n"
    "@seealso workbench.views, workbench.console, workbench.shortcuts\n"
    "@version 1\n"
    "\n"
    "# Taking a picture\n"
    "Open a model. Switch the photobooth on with Photobooth in the tool bar of the 3D view, with View and Photobooth, or with Ctrl+F12. The right side shows the photobooth, the 3D view shows exactly the frame of the photo with its background behind the model. Frame the model with the camera as always: left drag orbits, right drag pans, the wheel zooms, F frames the model. Then press Take picture, or F12. The line below the button says which files were written; a click on it shows the file.\n"
    "\n"
    "# Background\n"
    "A colour, or a picture of this computer or of the VFS that is placed to fit inside, to fill, stretched or centred. Transparent background leaves only the model in the photo, with alpha; the view shows squares where the photo is transparent.\n"
    "\n"
    "# Model, camera and lights\n"
    "The projection can be perspective or orthographic. The model can be turned, moved and scaled for the photo. The lights are the light rig of the view: change them here, save a copy under a name, rename, delete or reset a built-in rig.\n"
    "\n"
    "# Size and files\n"
    "Width and height up to 16384 pixels, with smoothing by supersampling; large pictures are rendered in tiles. Files: the picture as PNG, a separate mask, mip levels as PNG files, gupimg, DDS or KTX2, and a sidecar JSON that records the shot. Nothing is ever overwritten: each photo gets the next number.\n"
    "\n"
    "# Animation\n"
    "With a motion the photo is an animation: a clip of the model, or the model on a turntable, swaying or drifting, or the lights going to and fro. It is taken from one or more directions, evenly spread around the model, with one camera that has the whole motion in the picture; the angles are those of the view. Sizes lists the sizes that are made of the one photo. Files: a gupimg clip per direction with the durations of its frames, sheets with the trimmed frames, whose places are in the sidecar, and a contact sheet to judge the loop by.\n"
    "\n"
    "# The output folder\n"
    "Without a choice the photos go to AssetWorkbench Photobooth in your folder of pictures. Open photo output directory shows the folder in the file manager.\n"
    "\n"
    "# While a photo is taken\n"
    "The progress is shown; Cancel or Escape stops it before any file is written.\n"
    "\n"
    "# Console and command line\n"
    "photo takes a picture; photo take 1024x1024 ss=4 with other values once; photo settings, photo export <file>, photo import <file>, photo folder and photo rigs ([[workbench.console]]). Without a window: AssetWorkbench --offscreen --mount <point>=<folder> --photobooth <settings.json> <point>/<model> [--photobooth-out <folder>] [--photobooth-result <result.json>]. photo export writes such a settings file, with the light rig in it. photo take motion=turntable frames=24 sizes=256x256,128x128 takes an animation; in a settings file the members motion and sheet say the same.\n";

const char* const g_document_modes =
    "@id workbench.modes\n"
    "@title Modes and navigation\n"
    "@group Workbench\n"
    "@brief The modes of the window, how to move between them with the asset, and what happens to what is not saved or not ready.\n"
    "@seealso workbench.catalog, workbench.importing, workbench.photobooth, workbench.animator, workbench.rigging, workbench.packdesigner, workbench.shortcuts\n"
    "@version 1\n"
    "\n"
    "# The modes\n"
    "Asset Catalog (Ctrl+1) :: find, browse and look at what you have ([[workbench.catalog]]).\n"
    "Import and Conversion (Ctrl+2) :: what you can get: the online stores, the primary store, the jobs, the reports, bulk conversion ([[workbench.importing]]).\n"
    "Photobooth (Ctrl+3) :: pictures of an asset or of a queue of assets ([[workbench.photobooth]]).\n"
    "Animator (Ctrl+4) :: clips, motion, graphs and clip authoring ([[workbench.animator]]).\n"
    "Rigging (Ctrl+5) :: the skeleton, the rig mapping and the skin weights ([[workbench.rigging]]).\n"
    "Effects (Ctrl+6) :: the effect definitions of the packs, playing on the ground or on a character.\n"
    "Pack Designer (Ctrl+7) :: the list of what goes into the packs of a program, where it comes from, how it is made, and the build ([[workbench.packdesigner]]).\n"
    "\n"
    "# Moving between them\n"
    "The tabs at the top, the Mode menu and Ctrl+1 to Ctrl+7 switch the mode; the asset that is open goes along. Alt+Left goes back to the mode before and its place, Alt+Right forward again. The Catalog keeps its folder, scroll position and selection while you work in another mode. Each mode has its own menu next to the Mode menu (Asset, Jobs, Photo, Clip, Rig).\n"
    "\n"
    "# What is not saved\n"
    "Switching modes never asks: rig edits and clips stay in their mode, and its tab shows a *. Opening another asset or quitting asks for each document that is not saved.\n"
    "\n"
    "# What is not ready\n"
    "An asset that is in an online store and not in the primary store yet is offered for import first: Import and continue imports it and continues in the mode when it is there; Open in Import and Conversion shows it there. An asset whose original is gone and that has no converted file is offered for a reprocessing that downloads the original again. While an asset loads, the mode shows its progress.\n"
    "\n"
    "# In the developer console\n"
    "mode tells the mode, the asset and what is not saved; mode <catalog|import|photobooth|animator|rigging|effects|pack> [<vfs path>], mode back, mode forward, mode recent [<n>], mode layout [reset|save <name>|apply <name>|list|lint], mode panel <left|right|bottom> [fold|unfold|toggle], mode drawer [messages|jobs|changes|agent|off]. On the command line: --mode <id> with --open <vfs path>.\n";

const char* const g_document_catalog =
    "@id workbench.catalog\n"
    "@title Asset Catalog\n"
    "@group Workbench\n"
    "@brief Find and look at what you have: the grid of the content browser, the preview and the inspector, the viewer, and the handoffs to the other modes.\n"
    "@seealso workbench.opening, workbench.views, workbench.modes\n"
    "@version 1\n"
    "\n"
    "# The grid\n"
    "The middle shows the content browser: the files of this computer, the local VFS with the primary store and what is mounted, and the remote VFS of a connected store. The buttons at the top open a folder, an archive or a file ([[workbench.opening]]). A click selects an asset; the preview and the inspector at the right follow it.\n"
    "\n"
    "# The viewer\n"
    "A double click or Enter on a model, scene, texture, material or effect opens the viewer of the Catalog: the 3D view, the picture and the UV layout, with the inspector beside it. Esc or Backspace goes back to the grid.\n"
    "\n"
    "# Handoffs\n"
    "The buttons under the preview and the Asset menu open the asset in Photobooth (Ctrl+P), Animator (Ctrl+Shift+A) or Rigging (Ctrl+Shift+R); only the handoffs that apply to the kind are shown. Reveal (Ctrl+Shift+E) shows the asset that is open in the grid.\n"
    "\n"
    "# Packs\n"
    "The Asset menu holds the work on the pack that is shown: Convert for the engine of the window (Convert for Ogre or Convert for OgreNext), Re-index pack, the resource view, the presentation of the pack and More models.\n"
    "\n"
    "# In the developer console\n"
    "catalog, catalog grid, catalog viewer [<vfs path>], catalog reveal, catalog source <local|vfs|remote>, catalog search <words>, catalog select <vfs path>, catalog photobooth|animator|rigging.\n";

const char* const g_document_animator =
    "@id workbench.animator\n"
    "@title Animator\n"
    "@group Workbench\n"
    "@brief Clips, procedural motion and graphs of a model, the clip library retargeted, and clip authoring with key tracks.\n"
    "@seealso workbench.rigging, workbench.modes\n"
    "@version 1\n"
    "\n"
    "# The mode\n"
    "Left: the clips of the model and the clip library. Middle: the 3D view with the time line and the key tracks below it. Right: the tabs Clip (authoring), Graph (the parameters of a graph) and Rig (a summary of the rig mapping, with a link to Rigging).\n"
    "\n"
    "# Keys\n"
    "Space plays and pauses, Left and Right step a frame, Home and End go to the first and last frame, L switches the loop, K keys the posed joints, Shift+K keys all joints, Delete deletes the selected keys, Ctrl+N starts a new clip. Ctrl+Z, Ctrl+Y and Ctrl+S undo, redo and save the clip. The keys can be changed in the settings, page Input, group Animator.\n"
    "\n"
    "# In the developer console\n"
    "anim, anim play <name>, anim clip ..., anim library ..., anim tab clip|graph|rig, anim tracks all|keyed|selected|<words>.\n";

const char* const g_document_rigging =
    "@id workbench.rigging\n"
    "@title Rigging\n"
    "@group Workbench\n"
    "@brief The skeleton of a model: bind and pose test, the bone tools, the rig mapping, the skin weights, apply and cook.\n"
    "@seealso workbench.views, workbench.animator, workbench.modes\n"
    "@version 1\n"
    "\n"
    "# The mode\n"
    "Left: the bone tree. Middle: the 3D view with the tools. Right: the tabs Joint, Tool, Weights and Mapping.\n"
    "\n"
    "# Keys\n"
    "Q select, B add bone, C add chain, I insert a bone, Delete deletes the selected bones, F2 renames, Ctrl+Shift+P paints the skin weights, Ctrl+Shift+K applies and cooks. The letters are not taken while a text field has the focus. Ctrl+Z, Ctrl+Y and Ctrl+S undo, redo and save the rig edits. The keys can be changed in the settings, page Input, group Rigging.\n"
    "\n"
    "# Rig edits\n"
    "The rig edits are kept when you switch to another mode (the tab shows a *); opening another asset or quitting asks to save them. The Rig menu holds every tool and switch of the mode ([[workbench.views]] describes the joint edit and the painting in detail).\n"
    "\n"
    "# In the developer console\n"
    "rig, rig tool select|addbone|addchain|paint, rig tab joint|tool|weights|mapping, and the rig verbs of the joint edit, the bone tools and the painting.\n";

const char* const g_document_packdesigner =
    "@id workbench.packdesigner\n"
    "@title Pack Designer\n"
    "@group Workbench\n"
    "@brief Put assets together into packs for each platform: a list of items, their sources, how they are made, and the build.\n"
    "@seealso workbench.catalog, workbench.modes, workbench.shortcuts\n"
    "@version 1\n"
    "\n"
    "# What a project is\n"
    "A pack project is a file (*.packproject.json) with the items a program needs, the packs they go into, the targets and their quality variants. An item can be there before its source is: it is open until an asset is linked to it. Start with New project, Open project, or Import shopping list with a table (CSV) of names and paths.\n"
    "\n"
    "# The views\n"
    "Table (Alt+1) :: every item with its pack, path, source and status; edit a cell to change it.\n"
    "Tree (Alt+2) :: the files of the packs as they will be, with the place of every item and what is in conflict.\n"
    "Flow (Alt+3) :: the steps that make the selected item for each variant, from its source to the pack. Solid: the result is there. Dashed: the step will run. Thick, with a symbol: it failed or something is missing.\n"
    "The pack, the variant, the filter and the selection stay the same in every view.\n"
    "\n"
    "# Finding sources\n"
    "Find a source (Ctrl+F) goes to the Catalog; a bar under the menus keeps the item, also in the other modes. Show an asset and choose Link (Ctrl+L): it is linked, traced to its original, and the bar goes on with the next open item. Back to item returns to the row. In every mode the menu of an asset and the Edit menu have Link to item (Ctrl+Shift+L), Add as new item and Save for later (Ctrl+Shift+D). What is saved without a project waits in your settings until a project takes it over.\n"
    "\n"
    "# Targets, profiles and packs\n"
    "Targets and profiles :: which platforms and quality variants there are, and what each does with models, textures, sounds and videos.\n"
    "Pack configuration :: the codecs, the protection and the keys of a pack. Keys are only named here: the keys themselves are in the store of the credentials of this computer.\n"
    "\n"
    "# Build\n"
    "Build (F7) shows the plan first: what will run, what is reused and what is in the way. Start build (Ctrl+F7) makes the packs as a job; the workflow follows it.\n"
    "\n"
    "# Keys\n"
    "Every change can be undone (Ctrl+Z), also one that a script or an agent made. Ctrl+S saves the project. The keys can be changed in the settings, page Input, group Pack Designer.\n"
    "\n"
    "# In the developer console\n"
    "pack open <file>, pack save, pack undo, pack view table|tree|flow, pack find <item>, pack link <item>, and pack run <operation> <arguments as JSON> for every operation of the pack projects.\n";

const char* const* GetDocumentTexts( UInt32& count )
{GUCEF_TRACE;

    static const char* const texts[] =
    {
        g_document_overview, g_document_opening, g_document_views, g_document_importing, g_document_settings, g_document_console, g_document_shortcuts,
        g_document_photobooth, g_document_modes, g_document_catalog, g_document_animator, g_document_rigging, g_document_packdesigner
    };
    count = (UInt32) ( sizeof( texts ) / sizeof( texts[ 0 ] ) );
    return texts;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchHelp::CWorkbenchHelp( void )
    : m_source()
    , m_catalogue( GUCEF_NEW GUI::CHelpCatalogue() )
{GUCEF_TRACE;

    m_source = m_catalogue->CreateSharedPtr();
    UInt32 count = 0;
    const char* const* texts = GetDocumentTexts( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CString error;
        if ( !m_catalogue->AddDocumentText( texts[ i ], "the help of the workbench", error ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchHelp: A document of the help is refused: " << error );
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchHelp::~CWorkbenchHelp()
{GUCEF_TRACE;

    // the shared pointer owns the catalogue
    m_catalogue = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const GUI::THelpSourcePtr&
CWorkbenchHelp::GetSource( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

GUI::CHelpCatalogue&
CWorkbenchHelp::GetCatalogue( void )
{GUCEF_TRACE;

    return *m_catalogue;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHelp::SetShortcutRows( const CORE::CString::StringVector& actions, const CORE::CString::StringVector& chords )
{GUCEF_TRACE;

    GUI::CHelpDocument document;
    if ( !m_catalogue->GetTopic( TopicShortcuts, document ) )
        return;
    // the rows of an earlier call go, the text of the document stays
    GUI::CHelpDocument::TBlockVector kept;
    for ( size_t i=0; i<document.blocks.size(); ++i )
        if ( GUI::CHelpDocument::BLOCK_TABLE_ROW != document.blocks[ i ].kind )
            kept.push_back( document.blocks[ i ] );
    document.blocks = kept;
    for ( size_t i=0; i<actions.size() && i<chords.size(); ++i )
    {
        GUI::CHelpDocument::TBlock row( GUI::CHelpDocument::BLOCK_TABLE_ROW, CORE::CString::Empty );
        row.cells.push_back( actions[ i ] );
        row.cells.push_back( chords[ i ] );
        document.blocks.push_back( row );
    }
    m_catalogue->AddDocument( document );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchHelp::FindTopicOfWidget( const GUI::CWidget* widget ) const
{GUCEF_TRACE;

    for ( const GUI::CWidget* current = widget; GUCEF_NULL != current; current = current->GetParentWidget() )
    {
        const CORE::CString& topic = current->GetPropertyRef( GUI::EWidgetProperty_HelpTopic );
        if ( !topic.IsNULLOrEmpty() && m_catalogue->HasTopic( topic ) )
            return topic;
    }
    return TopicOverview;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHelp::Validate( CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    return m_catalogue->Validate( problems );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
