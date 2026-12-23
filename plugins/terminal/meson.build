if get_option('legacy_vala')
  edit_terminal_plugin = shared_module('edit-terminal',
    files('../../legacy/plugins/terminal/terminal_plugin.vala'),
    dependencies: [edit_lib_dep, gee_dep, dependency('libpeas-2'), dependency('vt-sit'), meson.get_compiler('c').find_library('m', required: false), meson.get_compiler('vala').find_library('posix')],
    install: true,
    install_dir: edit_plugin_dir / 'terminal',
  )
endif
install_data('terminal.plugin', install_dir: edit_plugin_dir / 'terminal')
