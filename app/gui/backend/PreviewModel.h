#pragma once
#include <QAbstractTableModel>
#include <QByteArray>
#include <QHash>
#include <QString>
#include <vector>
#include "../../core/types/PortInfo.h"

class PreviewModel : public QAbstractTableModel {
  Q_OBJECT
 public:
  enum RoleId {
    DirectionRole = Qt::UserRole + 1, BitDepthRole, NameRole,
    CommentRole, StatusRole, WidthKnownRole
  };
  explicit PreviewModel(QObject* parent = nullptr);
  int rowCount(const QModelIndex& parent = QModelIndex()) const override;
  int columnCount(const QModelIndex& parent = QModelIndex()) const override;
  QVariant data(const QModelIndex& index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;
  Q_INVOKABLE void setSearch(const QString& text);
  // 보이는 행 번호를 원본 포트 목록의 행 번호로 바꾼다(검색 필터 반영).
  Q_INVOKABLE int sourceRow(int visibleRow) const;
  void setPorts(std::vector<vpe::PortInfo> ports);
  int portCount() const;

 private:
  void rebuildVisible();
  std::vector<vpe::PortInfo> ports_;
  std::vector<int> visible_;
  QString search_;
};
