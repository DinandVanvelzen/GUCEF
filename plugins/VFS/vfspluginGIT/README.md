# vfspluginGIT

A VFS archive type `git` that presents the tree of a branch, a tag or a commit of a local or remote Git repository as a file tree:
read only by default, writeable on a branch when asked to (see Writing). Code that reads through the VFS (`CVFS::GetFile`, `CVFS::FetchFileAsync`, the `vfs` URI scheme) reads the files of the
repository without knowing about git.

* Names, kinds, sizes and the executable bit come from the tree objects of the commit (`git ls-tree`), one directory at a time.
* The bytes of a file come from its blob, streamed from a `git cat-file blob` process when the file is read. A blob is never held in
  memory as a whole; a read that continues where the last one ended continues the stream, a read further on skips ahead, a read
  that goes back starts the process again.
* A remote repository is kept as a bare repository (a partial clone) below `cacheFolder`. It is fetched without file contents when
  the server allows it (`uploadpack.allowFilter`), and git fetches the content of a file from the remote when that file is read
  (`lazyBlobs`, default on). A server that does not filter sends everything at the first fetch.
* The archive is a remote archive of gucefVFS (`VFS::CVfsRemoteArchive` over `VFS::CVfsRemoteArchiveCore`): the rule of a thread that
  must not wait, background fetches and their events, the persistent block cache, pins and the statistics are the generic
  layer's. The plugin supplies the tree (`CGitBackend`) and the bytes (`CGitBlockSource`).
* The revision of a file is the object id of its blob, of a directory the object id of its tree. A file that is the same in two
  commits has the same revision in both, so the block cache keeps what it holds of it when the archive moves to another commit.

## Backends: the git program (default) and libgit2 (optional)

The repository is used through the abstraction `CGitRepository` (resolve a ref, stat and list a tree, stream a blob, fetch, and for
writing: store a blob, make a commit from a parent and a set of changes, move a branch only when it is where it was expected, push).
`CGitSettings::backend` names the implementation: `git` (default) or `libgit2`.

* `git`, `CGitCliRepository`: the git program, started with `CORE::CProcess` of gucefCORE (pipes, environment, timeouts, no shell). It
  does everything, including partial clones, lazy blob fetches, every transport and credential mechanism of git, and the protocols that
  libgit2 lacks or supports late. The cost is a process per call (tens of milliseconds); the generic remote layer caches stat and list
  answers (`metadataTtlMs`), and the tree of a commit never changes, so the cost is paid once per directory per commit. This backend is
  in every build.
* `libgit2`, `CGitLibgit2Repository`: the libgit2 library, in a build that found it. `ModuleExtras.cmake` in the root of the module looks
  for libgit2 with pkg-config, then with `find_path` / `find_library` (`CMAKE_PREFIX_PATH`, or `-DVFSPLUGIN_GIT_LIBGIT2_ROOT=<prefix>`);
  `-DVFSPLUGIN_GIT_USE_LIBGIT2=OFF` switches the search off. A found library defines `GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2` for the module;
  without it the class is not compiled, `CGitRepository::IsLibgit2Available()` is false and a mount with `backend=libgit2` fails with the
  reason `the libgit2 backend is not part of this build of vfspluginGIT`. Differences with the git program: a remote is always fetched with
  its file contents (libgit2 has no partial clone, `lazyBlobs` has no effect), a blob that is held in a pack is read into memory as a whole
  when it is read (libgit2 streams loose objects only), a stale local branch that the remote no longer has is not pruned, deleting a branch
  that was just made (the undo of a failed push) is not atomic with the expected value, and `sshKeyFile` is given to libgit2 as a key file
  or the ssh agent is used. Credentials are given in the credential callback of libgit2 and only to the host of the repository URL.
  The hook that includes `ModuleExtras.cmake` is `GUCEF_config_common()` in `projects/CMake/Utils/GUCEFConfigTargets.cmake`: any module
  can carry such a file for settings that the generated build files cannot express.

The git program has to be on the search path (or named by `gitExecutable`) for the `git` backend, version 2.31 or newer (the credential
environment uses `GIT_CONFIG_COUNT`; negative refspecs need 2.29). Without it a mount fails with the reason `the git program "git" cannot be started`.

Every git process gets the same environment: `GIT_TERMINAL_PROMPT=0`, `GIT_ALLOW_PROTOCOL=file:git:http:https:ssh` (no `ext::` and
other helper transports), `GIT_OPTIONAL_LOCKS=0` (a read never writes into a repository), `LC_ALL=C`, and the credentials. The
repository, ref and path values are checked before they reach an argument: a ref or repository that starts with `-`, a ref with
control characters or `..`, and a subdirectory with `..` are refused.

A repository that belongs to another user is refused by git itself (`safe.directory`); configure git for it as usual.

## Mounting

The VFS needs a non empty actual archive path for a mount by settings: give the repository there as well (it is not interpreted).
What is mounted is given by the archive specific settings (`"ArchiveSpecificSetting.<key>"` in a configuration, `CGitSettings` in code,
`SaveToArchiveSettings()` writes them):

```cpp
VFSPLUGIN::GIT::CGitGlobal::Instance();       // when the application links the plugin; loading the plugin does the same

VFSPLUGIN::GIT::CGitSettings git;
git.repository = "https://git.example.org/team/project.git";    // or a path of a local repository
git.ref = "v1.2";                                                // branch, tag or commit id; empty is HEAD
git.subdirectory = "assets";                                     // optional: the root of the archive

VFS::CArchiveSettings settings;
settings.SetArchiveName( "project" );
settings.SetArchiveType( "git" );
settings.SetActualArchivePath( git.repository );
settings.SetMountPath( "/project/" );
git.SaveToArchiveSettings( settings );
VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( settings );
```

The typed route gives the reason of a refusal: `CGitArchive::LoadArchive( const CGitSettings&, archiveName )` and
`GetLastLoadFailureReason()`.

### Settings

| key | default | meaning |
|---|---|---|
| `repository` | | a path of a local repository (a work tree, a sub folder of one, or a bare repository), or a URL: `https://`, `http://`, `ssh://`, `git://`, `file://`, or the scp form `user@host:path` |
| `ref` | HEAD | a branch, a tag (also an annotated one), a commit id (full or abbreviated) or a revision expression such as `main~2`. For a remote, HEAD is the HEAD of the remote as it was last fetched |
| `subdirectory` | | the directory of the tree that is the root of the archive; the mount fails when it is not a directory of the tree |
| `username`, `token` | | credentials of a remote, see below |
| `usernameEnv`, `tokenEnv` | `GUCEF_GIT_USERNAME`, `GUCEF_GIT_TOKEN` | the environment variables that hold the credentials when the settings do not |
| `sshKeyFile` | | a private key file for ssh remotes (`GIT_SSH_COMMAND` with `IdentitiesOnly`); without it ssh uses its agent and configuration |
| `gitExecutable` | `git` | the git program |
| `cacheFolder` | `<temp>/gucef-vfsgit` | where the bare repository of a remote is kept: a folder per remote (its name and a hash of its URL) below it |
| `lazyBlobs` | true | a remote is fetched without file contents |
| `fetchOnMount` | true | a remote is fetched when mounted. A remote that cannot be reached is not an error when the clone has refs of an earlier fetch |
| `commandTimeoutMs` | 120000 | the time a git command for metadata may take (a fetch gets ten times that). Reading file contents has no limit but a stall of that length without data |
| `listVersionsDirectory` | false | the reserved directory `.versions` is part of the listing of the root (it can always be opened) |
| `maxVersions` | 100 | the most commits `ListVersions()` gives |
| `writeable`, `branch`, `commitMessageTemplate`, `authorName`, `authorEmail`, `authorNameEnv`, `authorEmailEnv`, `pushOnCommit`, `pushRemote`, `commitMode`, `commitBatchWindowMs`, `maxCommitRetries` | false, ref, `VFS: {action} {paths}`, env, env, `GUCEF_GIT_AUTHOR_NAME`, `GUCEF_GIT_AUTHOR_EMAIL`, false, `origin`, `perWrite`, 0, 16 | writing, see Writing |
| `backend` | `git` | `git` or `libgit2`, see Backends |
| `metadataTtlMs`, `maxCachedEntries`, `blockCacheFolder`, `blockCacheMaxBytes`, `blockCacheBlockBytes`, `cacheIdentity`, `readAheadAfterBlocks`, `readAheadBlocks`, `maxBlocksPerFetch`, `maxBackgroundFetches`, `maxQueuedFetches`, `fetchThreadPool`, `refetchPinned`, `offlineListings` | as in gucefVFS | the settings of the generic remote layer, as the other remote archives have them |

### Credentials

* Sources, in order: `username` / `token` of the settings, the user and password of an `http(s)` URL, the environment variables named by
  `usernameEnv` / `tokenEnv`. A user and password in a URL are taken out of it before anything else sees the URL.
* For `http(s)` remotes they are sent as a Basic `Authorization` header that is scoped to the scheme and host of the repository
  (`http.<scheme>://<host>/.extraHeader`, set through `GIT_CONFIG_COUNT` / `GIT_CONFIG_KEY_n` / `GIT_CONFIG_VALUE_n` in the
  environment of the git process). The header exists only in that environment: not in an argument of a process, not in the
  configuration or any file of the clone, not in a log. Text of git that is quoted in a failure reason is scrubbed of the token.
* `SaveToValueList()` / `SaveToArchiveSettings()` leave `username` and `token` out.
* ssh remotes use the agent, `sshKeyFile` and the ssh configuration, as git does. A password or token is not used for them.
* The environment of a git process is readable by the same user (`/proc/<pid>/environ`), as any environment is.

## Versions

Every branch and tag is a version of the tree, and the archive shows them next to the tree that is served:

* `.versions/<name>/...` is the tree of the version. `<name>` is a branch or tag with `~` for each `/` (`~` cannot be part of a ref
  name), so branch `feature/x` is `.versions/feature~x`, or a commit id, full or abbreviated: `.versions/3fa9c1d/src/a.cpp`.
  The directory `.versions` lists the branches and tags. A version is read through the same block cache: a file that did not change
  is the same blob and is not read again.
* `CGitArchive::ListVersions()` lists the branches and tags (with the commit they point at, the peeled commit of an annotated tag)
  and the newest `maxVersions` commits of the history of the commit that is served (id, subject, time).
* `CGitArchive::SwitchVersion( ref )` moves the archive to another commit; what the layer knows of the old tree is dropped. Files
  that are open keep reading their own blob.
* `Refresh()` (`CVFS::RefreshArchive()`) fetches a remote and moves to the new commit of the ref that is served when that ref is a branch
  or HEAD that moved; a tag, a commit id and an unchanged branch give `REFRESH_UNCHANGED`. It is refused on a thread that must not wait.

The time of a file is the committer time of the commit that is served; git has no time per file. A symbolic link is a file whose
content is its target text. Submodules are not part of the tree. Mode bits other than the executable bit are not shown.

## Writing

Writing is opt in: `writeable` (default false). A mount that is not writeable has `IsWriteable()` false and `StoreAsFile()`, `GetFile()` for
writing, `DeleteFile()` and `MoveFile()` fail. A writeable mount commits what is written on a branch.

```cpp
VFSPLUGIN::GIT::CGitSettings git;
git.repository = "/srv/git/project.git";        // a bare repository, a work tree repository, or a URL
git.writeable = true;
git.branch = "main";                             // the branch that commits are made on (default: ref)
git.authorName = "Build service";                // default: GUCEF_GIT_AUTHOR_NAME, then "GUCEF VFS"
git.authorEmail = "build@example.org";           // default: GUCEF_GIT_AUTHOR_EMAIL, then "gucef-vfs@localhost"
git.pushOnCommit = true;                         // every commit is pushed (never forced)
```

How a write becomes a commit:

* The content of a write is stored as a blob of the repository at once (`git hash-object -w`, or the object database of libgit2) and the
  change (a file with that blob, or a deleted file) is held as an uncommitted change in the working view of the archive. `Stat()`, listings
  and reads of the archive show the working view, so a write can be read back before it is committed. A write of a file that is open for
  writing (`GetFile( path, "wb", 0, true )`) goes to a staging file and becomes the content when the handle is flushed and when it ends; the
  blob is made from the file, so a file of any size is written without being held in memory. Only `"wb"` is supported, and a file that is
  there is only opened for writing with `overwrite`; `StoreAsFile()` with an offset, append and read-write modes, directory operations and
  `MoveFileAtomically()` are not offered (a git tree has no empty directories). A move keeps the blob, and a file that is written again keeps its executable bit.
* A commit takes the uncommitted changes: a temporary index file is filled with the tree of the parent (`read-tree`), the changes are applied
  (`update-index --index-info`), the tree is written (`write-tree`) and the commit is made (`commit-tree`, author and committer from the settings,
  message from `commitMessageTemplate`). The branch is then moved with `update-ref <branch> <new> <expected old>`: the reference store only
  takes the update when the branch is still where the commit was built on, which makes the update atomic. libgit2 does the same with an in-memory
  index and `git_reference_create_matching`. A branch that does not exist is made by the first commit, from HEAD.
* `commitMessageTemplate` (default `VFS: {action} {paths}`) has `{action}` (store, delete, move, mixed), `{paths}` (the changed paths, at most eight), `{count}` and `{path}` (the first one).
* `commitMode`: `perWrite` (default; every write, delete or move is a commit, or with `commitBatchWindowMs` > 0 the changes that come within that
  time of the first uncommitted one share a commit, made by a thread of the writer), `onFlush` (a commit when a written file is flushed and on
  `CGitArchive::CommitPending()`) and `onUnmount` (only on `CommitPending()` and when the archive is unloaded). What is uncommitted at unload is committed
  then, in every mode; `Refresh()` commits first as well.
* Conflicts: when the branch moved since the changes were made (another writer was first), the commit is built again on the new tip, as long as
  none of the files that it changes was changed by that tip (a file that the tip made the same as the write wants is no conflict). A file that
  was changed gives `GITWRITE_CONFLICT`: nothing is committed, the write call returns false, and the write is taken out of the working view. A branch that keeps moving gives
  `GITWRITE_BRANCH_BUSY` after `maxCommitRetries` tries (default 16, with a short random wait between them) and the write can be repeated.
  `CGitArchive::GetLastWriteFailure()` and `GetLastWriteFailureKind()` give the reason of the last failure (`EGitWriteFailure`); it is also logged.
  In the modes that commit later, a failed commit leaves the changes uncommitted and the next `CommitPending()` tries again.
* Pushing: `pushOnCommit` pushes every commit to `origin` for a remote repository (the clone below `cacheFolder`) and to `pushRemote` (default
  `origin`) for a local one, with `git push <commit>:refs/heads/<branch>` and no force of any kind, so a remote that has commits that the branch does not
  have rejects the push. A remote repository is fetched before each commit that is pushed, so the commit goes on top of the remote branch (a local
  branch of the clone follows the remote branch as long as it has no commits that are not pushed). A push that is not accepted is taken back (the branch is moved back to where it was) and
  the write fails with `GITWRITE_PUSH_REJECTED` or `GITWRITE_PUSH_FAILED`. Without `pushOnCommit` the commits stay in the repository (the clone, for a remote) and a fetch does not drop them.
  Credentials for a push are the ones of reading: environment only (`GUCEF_GIT_USERNAME`, `GUCEF_GIT_TOKEN`) or the settings, never in an argument, the configuration of a
  repository, a message or a log.
* Refused: `ref` that is a tag or a commit id (the mount fails with the reason), `branch` that is a tag, a name that git does not allow, a branch that is
  checked out in a work tree of a local repository (moving it would leave that work tree out of date: write to another branch or a bare repository),
  `SwitchVersion()` on a writeable archive, and every write below `.versions` or to a path that is not usable in a tree (`..`, `.git`, a file as parent, a directory in the way).

A written file has the time of the write until it is committed and the time of the commit after.

## Platforms

There is no platform specific code: the only platform contact is `CORE::CProcess`, which has implementations for Windows and the POSIX
systems. A platform that cannot start the git program refuses the mount with that reason.

## Tests

`tests/vfspluginGIT_TestApp` creates repositories on the fly in temporary directories (several commits, an annotated and a lightweight
tag, a branch with a `/` in its name, a subdirectory, an executable, a symlink entry, an empty file, a file with every byte value and a
3 MiB blob) and runs: mounting at every kind of ref, refusals, reading and ranges, versions, switching and refreshing, the read only
rule, concurrent readers, credential handling, the archive conformance suite of gucefVFS (local and remote, read only and writeable, with
the write cases), and remotes through `file://`, a local `git daemon` (`git://`) and a local http smart server with basic authentication
(`git http-backend` behind a small python script, started only when `python3` is there). The write tests run for every backend of the build:
stores, deletes and moves as commits, the author and message, the commit modes and the batching window, refusals, a branch that is made,
concurrent writers racing on one branch (several archives and threads, no write lost, `git fsck` clean), a conflict, a large blob (24 MiB)
written and read in pieces, a clone of the result read back, pushes to a bare repository, to the git daemon and to the http server, a
rebase on a moved remote, a rejected push that is not forced, and the credentials (from the environment) not being in the clone, the
pushed repository, a failure reason or the log. No test uses the internet or a real credential. Groups can be named on the
command line: `archive`, `remote`, `conformance`, `write`.
