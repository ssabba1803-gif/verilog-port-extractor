#include "PreviewModel.h"
#include "../../core/exporter/PortsTable.h"

PreviewModel::PreviewModel(QObject* parent) : QAbstractTableModel(parent) {}

int PreviewModel::rowCount(const QModelIndex& p) const {
  return p.isValid() ? 0 : static_cast<int>(visible_.size());
}

int PreviewModel::columnCount(const QModelIndex& p) const {
  return p.isValid() ? 0 : 3;
}

QVariant PreviewModel::data(const QModelIndex& index, int role) const {
  if (!index.isValid()) { return {}; }
  const vpe::PortInfo& p = ports_[visible_[index.row()]];
  const QString depth = QString::fromStdString(vpe::bitDepthText(p));
  if (role == DirectionRole) {
    return QString::fromStdString(p.direction);
  }
  if (role == BitDepthRole) { return depth; }
  if (role == NameRole) { return QString::fromStdString(p.name); }
  if (role == CommentRole) { return QString::fromStdString(p.comment); }
  if (role == StatusRole) { return QString::fromStdString(p.warning); }
  if (role == WidthKnownRole) { return p.widthKnown; }
  if (role != Qt::DisplayRole) { return {}; }
  if (index.column() == 0) { return QString::fromStdString(p.direction); }
  if (index.column() == 1) { return depth; }
  if (index.column() == 2) { return QString::fromStdString(p.name); }
  return {};
}

QHash<int, QByteArray> PreviewModel::roleNames() const {
  return {{DirectionRole, "direction"}, {BitDepthRole, "bitDepth"},
          {NameRole, "name"}, {CommentRole, "comment"},
          {StatusRole, "status"}, {WidthKnownRole, "widthKnown"}};
}

void PreviewModel::setSearch(const QString& text) {
  search_ = text.trimmed();
  beginResetModel();
  rebuildVisible();
  endResetModel();
}

void PreviewModel::setPorts(std::vector<vpe::PortInfo> ports) {
  beginResetModel();
  ports_ = std::move(ports);
  search_.clear();
  rebuildVisible();
  endResetModel();
}

int PreviewModel::portCount() const { return static_cast<int>(ports_.size()); }

void PreviewModel::rebuildVisible() {
  visible_.clear();
  std::string needle = search_.toStdString();
  for (size_t i = 0; i < ports_.size(); ++i) {
    if (!needle.empty() &&
        ports_[i].name.find(needle) == std::string::npos) {
      continue;
    }
    visible_.push_back(static_cast<int>(i));
  }
}
