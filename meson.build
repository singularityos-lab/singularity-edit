project('singularity-edit', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-edit"', language: 'c')
subdir('po')

foundation_binary = get_option('foundation_binary')
foundation_mcp_binary = get_option('foundation_mcp_binary')

if get_option('legacy_vala')
  add_languages('vala', native: false)

  gnome = import('gnome')

  gtk_dep       = dependency('sit-1')
  gee_dep       = dependency('gee-0.8')
  gtksource_dep = dependency('gtksourceview-5')
  webview_dep   = dependency('sit-web-view')
  json_dep      = dependency('json-glib-1.0')

  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  # Tree-sitter runtime + bundled grammars (Go, Rust, Python, TypeScript, TSX).
  # The C sources live in the desktop repo under vendor/ (two levels up when we
  # are built as a subproject of singularity-desktop).
  ts_root = 'vendor'
  ts_runtime_inc = include_directories(
    ts_root / 'tree-sitter' / 'lib' / 'include',
    ts_root / 'tree-sitter' / 'lib' / 'src',
  )
  ts_public_inc  = include_directories(ts_root / 'tree-sitter' / 'lib' / 'include')

  ts_runtime_lib = static_library('tree-sitter-runtime',
    ts_root / 'tree-sitter' / 'lib' / 'src' / 'lib.c',
    include_directories: ts_runtime_inc,
    c_args: ['-std=c11', '-D_GNU_SOURCE', '-fvisibility=hidden', '-Wno-unused-parameter'],
  )

  ts_grammar_args = ['-fvisibility=hidden', '-Wno-unused-parameter',
                     '-Wno-unused-but-set-variable', '-Wno-sign-compare']

  ts_go_lib = static_library('tree-sitter-go-grammar',
    ts_root / 'tree-sitter-go' / 'src' / 'parser.c',
    include_directories: [include_directories(ts_root / 'tree-sitter-go' / 'src'), ts_runtime_inc],
    c_args: ts_grammar_args,
  )
  ts_rust_lib = static_library('tree-sitter-rust-grammar',
    ts_root / 'tree-sitter-rust' / 'src' / 'parser.c',
    ts_root / 'tree-sitter-rust' / 'src' / 'scanner.c',
    include_directories: [include_directories(ts_root / 'tree-sitter-rust' / 'src'), ts_runtime_inc],
    c_args: ts_grammar_args,
  )
  ts_python_lib = static_library('tree-sitter-python-grammar',
    ts_root / 'tree-sitter-python' / 'src' / 'parser.c',
    ts_root / 'tree-sitter-python' / 'src' / 'scanner.c',
    include_directories: [include_directories(ts_root / 'tree-sitter-python' / 'src'), ts_runtime_inc],
    c_args: ts_grammar_args,
  )
  ts_typescript_lib = static_library('tree-sitter-typescript-grammar',
    ts_root / 'tree-sitter-typescript' / 'typescript' / 'src' / 'parser.c',
    ts_root / 'tree-sitter-typescript' / 'typescript' / 'src' / 'scanner.c',
    include_directories: [include_directories(ts_root / 'tree-sitter-typescript' / 'typescript' / 'src'), ts_runtime_inc],
    c_args: ts_grammar_args,
  )
  ts_tsx_lib = static_library('tree-sitter-tsx-grammar',
    ts_root / 'tree-sitter-typescript' / 'tsx' / 'src' / 'parser.c',
    ts_root / 'tree-sitter-typescript' / 'tsx' / 'src' / 'scanner.c',
    include_directories: [include_directories(ts_root / 'tree-sitter-typescript' / 'tsx' / 'src'), ts_runtime_inc],
    c_args: ts_grammar_args,
  )

  ts_dep = declare_dependency(
    link_with: [ts_runtime_lib, ts_go_lib, ts_rust_lib, ts_python_lib, ts_typescript_lib, ts_tsx_lib],
    include_directories: [ts_public_inc, include_directories('legacy/src')],
  )

  subdir('ui')

  resources = gnome.compile_resources(
    'singularity-edit-resources',
    'resources/dev.sinty.edit.gresource.xml',
    source_dir: [meson.current_source_dir(), meson.current_build_dir()],
    dependencies: main_ui
  )

  edit_lib = shared_library('singularity-edit-1',
    files('legacy/lib/api.vala', 'legacy/lib/dsh.vala', 'legacy/lib/workbench.vala'),
    dependencies: [gtk_dep, gtksource_dep, libsingularity_dep],
    vala_header: 'singularity-edit.h',
    vala_vapi: 'singularity-edit-1.vapi',
    version: '1.0.0',
    install: true,
    install_dir: [true, get_option('includedir') / 'singularity-edit-1', get_option('datadir') / 'vala' / 'vapi'],
  )
  edit_lib_dep = declare_dependency(
    link_with: edit_lib,
    include_directories: include_directories('.'),
    dependencies: [gtk_dep, gtksource_dep, libsingularity_dep],
  )
  pkgconfig = import('pkgconfig')
  pkgconfig.generate(edit_lib,
    name: 'singularity-edit-1',
    description: 'Plugin API for Singularity Edit',
    subdirs: 'singularity-edit-1',
    requires: ['sit-1', 'gtksourceview-5', 'singularity-1.0'],
  )
  install_data('legacy/lib/singularity-edit-1.deps', install_dir: get_option('datadir') / 'vala' / 'vapi')

  sources = files(
    'legacy/src/main.vala',
    'legacy/src/status_bar.vala',
    'legacy/src/find_bar.vala',
    'legacy/src/file_browser_pane.vala',
    'legacy/src/editor_tab.vala',
    'legacy/src/markdown.vala',
    'legacy/src/window.vala',
    'legacy/src/app.vala',
    'legacy/src/agent_intents.vala',
    'legacy/src/cloud_actions.vala',
    'legacy/src/ts_lang_registry.vala',
    'legacy/src/ts_predicates.vala',
    'legacy/src/ts_highlighter.vala',
    'legacy/src/ts_outline.vala',
    'legacy/src/ts_folding.vala',
    'legacy/src/lsp/lsp_client.vala',
    'legacy/src/lsp/lsp_edits.vala',
    'legacy/src/lsp/lsp_manager.vala',
    'legacy/src/lsp/lsp_document.vala',
    'legacy/src/lsp/problems_view.vala',
    'legacy/src/dap/dap_client.vala',
    'legacy/src/dap/debug_session.vala',
    'legacy/src/dap/debug_targets.vala',
    'legacy/src/dap/debug_views.vala',
    'legacy/src/dap/debug_controller.vala',
    'legacy/src/project/tasks.vala',
    'legacy/src/project/project_search.vala',
    'legacy/src/collab/edit_collab.vala',
    'legacy/src/tree-sitter.vapi',
  )

  executable('singularity-edit',
    sources + [resources],
    dependencies: [gtk_dep, gee_dep, gtksource_dep, webview_dep, json_dep, libsingularity_dep, ts_dep, edit_lib_dep],
    install_rpath: get_option('prefix') / get_option('libdir'),
    install: true
  )

  test_queries = executable('test-queries',
    files('legacy/tests/test_queries.vala', 'legacy/src/ts_lang_registry.vala',
          'legacy/src/ts_predicates.vala', 'legacy/src/tree-sitter.vapi'),
    dependencies: [gtk_dep, ts_dep],
  )
  test('queries', test_queries,
    env: ['SINGULARITY_EDIT_TEST_QUERIES=' + meson.current_source_dir() / 'data' / 'queries'],
  )

  test('line-diff', executable('test-line-diff', files('legacy/tests/test_line_diff.vala'),
    dependencies: [gtk_dep, gee_dep, libsingularity_dep]))

  test('dsh', executable('test-dsh', files('legacy/tests/test_dsh.vala'),
    dependencies: [edit_lib_dep]))

  executable('test-plugin-catalog', files('legacy/tests/test_plugin_catalog.vala'),
    dependencies: [gtk_dep, gee_dep, libsingularity_dep, dependency('libpeas-2')])
elif foundation_binary == ''
  foundationc = find_program('foundationc')
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-edit', check: true)
  custom_target('singularity-edit',
    output: 'singularity-edit',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-edit',
              '--backend', 'llvm', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
else
  install_data(foundation_binary,
    rename: 'singularity-edit',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
endif

if not get_option('legacy_vala')
  if foundation_mcp_binary == ''
    run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-edit-mcp', check: true)
    custom_target('singularity-edit-mcp',
      output: 'singularity-edit-mcp',
      command: [find_program('foundationc'), 'build', meson.current_source_dir() / 'singularity-edit-mcp',
                '--backend', 'llvm', '-o', '@OUTPUT@'],
      build_always_stale: true,
      build_by_default: true,
      install: true,
      install_dir: get_option('libexecdir')
    )
  else
    install_data(foundation_mcp_binary,
      rename: 'singularity-edit-mcp',
      install_mode: 'rwxr-xr-x',
      install_dir: get_option('libexecdir')
    )
  endif
endif

subdir('plugins')

install_subdir('data/snippets',
  install_dir: get_option('datadir') / 'singularity-edit',
  strip_directory: false,
)

install_subdir('data/language-specs',
  install_dir: get_option('datadir') / 'singularity-edit',
  strip_directory: false,
)

install_subdir('data/queries',
  install_dir: get_option('datadir') / 'singularity-edit',
  strip_directory: false,
)

install_data('data/capabilities/dev.sinty.Collab.Code1.ini',
  install_dir: get_option('datadir') / 'singularity' / 'capabilities'
)

install_data('data/dev.sinty.edit.desktop',
  install_dir: get_option('datadir') / 'applications'
)
install_data('data/dev.sinty.edit.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)
install_data('data/dev.sinty.edit.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)
install_data('data/icons/dev.sinty.edit.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)
if not get_option('legacy_vala')
  install_subdir('data/icons/scalable/actions',
    install_dir: get_option('datadir') / 'singularity-edit' / 'icons',
    strip_directory: true,
  )
endif

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.edit.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
      'data/icons/iride/layers/011.svg',
      'data/icons/iride/layers/tratto-0.svg',
      'data/icons/iride/layers/tratto-1.svg',
      'data/icons/iride/layers/tratto-2.svg',
      'data/icons/iride/layers/tratto-3.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif


install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
